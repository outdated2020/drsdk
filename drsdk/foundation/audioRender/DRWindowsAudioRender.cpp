#include "DRWindowsAudioRender.h"
#include "DRUtils.h"
#include "DRAudioSampleAllocator.h"
#include <chrono>
extern "C" {
#include "libswresample/swresample.h"
#include "libavutil/avutil.h"
}

void copyPlanarSamples(float* dst, float** src, int offset, int sampleNum) {
	for (int i = 0; i < sampleNum; ++i) {
		*(dst + i * 2) = *(src[0] + offset + i);
		*(dst + i * 2 + 1) = *(src[1] + offset + i);
	}
}

namespace drsdk
{
	DRWASAPINotify::DRWASAPINotify(DRWindowsAudioRender)
	{
	}

	STDMETHODIMP_(HRESULT __stdcall) DRWASAPINotify::OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR id)
	{
		render->setDefaultDevice(flow, role, id);
		return S_OK;
	}

	DRWindowsAudioRender::DRWindowsAudioRender()
	{
		m_hReceiveEvent = CreateEvent(nullptr, false, false, nullptr);
		m_hStopEvent = CreateEvent(nullptr, true, false, nullptr);
	}

	DRWindowsAudioRender::~DRWindowsAudioRender()
	{
		stop();
		destory();
	}

	DRResult DRWindowsAudioRender::init()
	{
		if (m_pRenderClient) {
			DRLOGW("Already init!");
			return DRR_OK;
		}

		//auto hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
		HRESULT hr = S_OK;

		hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, 
			CLSCTX_ALL, __uuidof(IMMDeviceEnumerator), (void**)(m_pEnumer.GetAddressOf()));

		DR_ASSERT(hr == S_OK);

		//hr = m_pEnumer->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, m_pCollecter.GetAddressOf());

		//DR_ASSERT(hr == S_OK);

		hr = m_pEnumer->GetDefaultAudioEndpoint(eRender, eConsole, m_pDevice.GetAddressOf());

		DR_ASSERT(hr == S_OK);

		hr = m_pDevice->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(m_pAudioClient.GetAddressOf()));

		WAVEFORMATEX* wfmt = nullptr;
		hr = m_pAudioClient->GetMixFormat(&wfmt);

		auto formatExt = reinterpret_cast<WAVEFORMATEXTENSIBLE*>(wfmt);

		m_sampleRate = formatExt->Format.nSamplesPerSec;
		m_nChannel = formatExt->Format.nChannels;

		DWORD flag = AUDCLNT_STREAMFLAGS_EVENTCALLBACK;
		hr = m_pAudioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, flag, 10000000, 0, wfmt, nullptr);

		DR_ASSERT(hr == S_OK);

		m_pAudioClient->GetStreamLatency(&m_hnsLatency);

		hr = m_pAudioClient->SetEventHandle(m_hReceiveEvent);

		m_pAudioClient->GetBufferSize(&m_bufferSize);

		hr = m_pAudioClient->GetService(__uuidof(IAudioRenderClient), (void**)m_pRenderClient.GetAddressOf());

		//CoUninitialize();

		CoTaskMemFree(wfmt);

		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::start()
	{
		DR_ASSERT(m_pAudioClient != nullptr);

		if (!m_pAudioClient) {
			return DRR_INVALID_STATE;
		}

		m_renderThread = std::thread(&DRWindowsAudioRender::renderAudioThread, this);

		auto hr = m_pAudioClient->Start();

		if (hr != S_OK) {
			DRLOGW("IAudioClient start failed, ret = %d", hr);
			return DRR_INVALID_STATE;
		}

		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::inputSample(std::shared_ptr<DRAudioPipeline> pipeline)
	{
		DRLOGW("get sample pts : %lld", pipeline->sample->getMediaTime());

		auto newSample = pipeline->pcontext->getAudioSampleAllocater()->allocAudioSampleBuffer(DRAUDIO_SAMPLE_FLT, m_nChannel, m_sampleRate, 1024, nullptr);

		resampleAndEnqueue(pipeline->sample);

		return DRR_OK;
	}

	void DRWindowsAudioRender::setDefaultDevice(EDataFlow flow, ERole role, LPCWSTR id)
	{
	}

	void DRWindowsAudioRender::cleanUp()
	{
		while (m_sampleQueue.size() > 0) {
			m_sampleQueue.pop();
		}
	}

	void DRWindowsAudioRender::destory()
	{		
		SAFE_RELEASEANDGETADDRESSOF(m_pEnumer);
		SAFE_RELEASEANDGETADDRESSOF(m_pDevice);
		
		SAFE_RELEASEANDGETADDRESSOF(m_pRenderClient);

		SAFE_RELEASEANDGETADDRESSOF(m_pAudioClient);
	}

	DRResult DRWindowsAudioRender::resampleAndEnqueue(const std::shared_ptr<IDRAudioSample>& samples)
	{
		std::lock_guard<std::mutex> lk(m_queueMutex);

		//if (samples->getSampleRate() == m_sampleRate && samples->getSampleChannel() == m_nChannel) {
		//	m_sampleQueue.push(samples);
		//}

		m_sampleQueue.push(samples);

		return DRR_OK;
	}

	void DRWindowsAudioRender::renderAudioThread()
	{
		const HANDLE signals[2] = { m_hReceiveEvent, m_hStopEvent };

		HRESULT hr = S_OK;
		UINT32 numFramesPadding = 0;
		UINT32 numFramesAvailable = 0;
		UINT32 numWrittenFrameNum = 0;
		BYTE* pData = nullptr;

		hr = m_pRenderClient->GetBuffer(m_bufferSize, &pData);
		memset(pData, 0, m_bufferSize * sizeof(float) * m_nChannel);
		hr = m_pRenderClient->ReleaseBuffer(m_bufferSize, 0);

		while (true) {
			numWrittenFrameNum = 0;
			numFramesAvailable = 0;

			hr = WaitForMultipleObjects(2, signals, false, 100);
			if (hr == WAIT_OBJECT_0) {
				hr = m_pAudioClient->GetCurrentPadding(&numFramesPadding);
				numFramesAvailable = m_bufferSize - numFramesPadding;
				if (numFramesAvailable <= 0) {
					continue;
				}
				hr = m_pRenderClient->GetBuffer(numFramesAvailable, &pData);
				if (FAILED(hr)) {
					hr = m_pRenderClient->ReleaseBuffer(numWrittenFrameNum, 0);
					continue;
				}
				DWORD flag = 0;
				{
					std::lock_guard<std::mutex> lk(m_queueMutex);
					if (m_sampleQueue.size() || m_usingSample) {

						//using samples 
						//TODO£ºimpl AudioSampleBufferQueue
						if (m_usingSample && m_nOffset) {
							int64_t sampleNum = m_usingSample->getSampleNum();
							DRAudioSampleData data;
							m_usingSample->getSampleData(data);
							
							if (numFramesAvailable >= (sampleNum - m_nOffset)) {	//get all leave samples
								//memcpy(pData, data.data + m_nOffset * sizeof(float) * m_nChannel, (sampleNum - m_nOffset) * sizeof(float) * m_nChannel);
								copyPlanarSamples(reinterpret_cast<float*>(pData), reinterpret_cast<float**>(data.data), m_nOffset, (sampleNum - m_nOffset));
								int partWrittenSample = sampleNum - m_nOffset;
								numFramesAvailable = numFramesAvailable - partWrittenSample;
								numWrittenFrameNum += (sampleNum - m_nOffset);
								m_usingSample = nullptr;
								m_nOffset = 0;

								if (m_nOffset < 0) {
									DebugBreak();
								}
							}
							else {								
								//memcpy(pData, data.data + m_nOffset * sizeof(float) * m_nChannel, numFramesAvailable * sizeof(float) * m_nChannel);
								copyPlanarSamples(reinterpret_cast<float*>(pData), reinterpret_cast<float**>(data.data), m_nOffset, numFramesAvailable);
								m_nOffset += numFramesAvailable;
								numWrittenFrameNum = numFramesAvailable;
								numFramesAvailable = 0;

								if (m_nOffset < 0) {
									DebugBreak();
								}
							}
						}


						if (numFramesAvailable > 0 && m_sampleQueue.size()) {
							auto samples = m_sampleQueue.front();
							m_sampleQueue.pop();
							int64_t sampleNum = samples->getSampleNum();
							int inputSampleNum = (std::min)(sampleNum, static_cast<int64_t>(numFramesAvailable));
							DRAudioSampleData data;
							samples->getSampleData(data);
							//memcpy(pData + numWrittenFrameNum * sizeof(float) * m_nChannel, data.data, inputSampleNum * sizeof(float) * m_nChannel);
							copyPlanarSamples(reinterpret_cast<float*>(pData + numWrittenFrameNum * sizeof(float) * m_nChannel), reinterpret_cast<float**>(data.data), 0, inputSampleNum);
							if (inputSampleNum < sampleNum) {
								m_usingSample = samples;
								m_nOffset = inputSampleNum;
							}
							numWrittenFrameNum += inputSampleNum;

							if (m_nOffset < 0) {
								DebugBreak();
							}
						}

					}
					else {
						numWrittenFrameNum = numFramesAvailable;
						flag = AUDCLNT_BUFFERFLAGS_SILENT;
					}
				}
				hr = m_pRenderClient->ReleaseBuffer(numWrittenFrameNum, flag);
			}
			else if (hr == WAIT_OBJECT_0 + 1) {
				break;
			}
		}
	}

	DRResult DRWindowsAudioRender::stop()
	{
		if (!m_pAudioClient) {
			return DRR_INVALID_STATE;
		}

		SetEvent(m_hStopEvent);

		if (m_renderThread.joinable()) {
			m_renderThread.join();
		}

		auto hr = m_pAudioClient->Stop();

		if (hr != S_OK) {
			DRLOGW("IAudioClient stop failed, ret = %d", hr);
			return DRR_INVALID_STATE;
		}

		return DRR_OK;
	}

	
}
