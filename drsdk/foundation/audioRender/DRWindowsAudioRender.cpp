#include "DRWindowsAudioRender.h"
#include "DRUtils.h"
#include "DRAudioSampleAllocator.h"
#include <chrono>
extern "C" {
#include "libavutil/avutil.h"
#include "libavutil/opt.h"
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
		m_smtFormat = DRAUDIO_SAMPLE_FLT;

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

		resampleAndEnqueue(pipeline);

		return DRR_OK;
	}

	void DRWindowsAudioRender::setDefaultDevice(EDataFlow flow, ERole role, LPCWSTR id)
	{
	}

	void DRWindowsAudioRender::cleanUp()
	{
		m_resampleQueue->reset();
	}

	void DRWindowsAudioRender::destory()
	{		
		if (m_pSwrCtx) {
			swr_free(&m_pSwrCtx);
			m_pSwrCtx = nullptr;
		}

		if (m_resampleQueue) {
			m_resampleQueue = nullptr;
		}

		SAFE_RELEASEANDGETADDRESSOF(m_pEnumer);
		SAFE_RELEASEANDGETADDRESSOF(m_pDevice);
		
		SAFE_RELEASEANDGETADDRESSOF(m_pRenderClient);

		SAFE_RELEASEANDGETADDRESSOF(m_pAudioClient);
	}

	DRResult DRWindowsAudioRender::resampleAndEnqueue(std::shared_ptr<DRAudioPipeline> pipeline)
	{
		std::unique_lock<std::mutex> lk(m_queueMutex);

		auto srcSample = pipeline->sample;

		if (srcSample->getSampleRate() == m_sampleRate && srcSample->getSampleChannel() == m_nChannel && srcSample->getSampleFormat() == m_smtFormat) {
			
			if (!m_resampleQueue) {
				m_resampleQueue = std::make_shared<DRAudioBufferQueue>(1024 * 1024, m_smtFormat, m_nChannel);
			}

			DRAudioSampleData sampleData{};
			srcSample->getSampleData(sampleData);
			m_resampleQueue->enqueueBuffer((const void**)(sampleData.data), srcSample->getSampleNum());
			

			return DRR_OK;
		}

		int srcSampleRate = srcSample->getSampleRate();
		int srcSampleNum = srcSample->getSampleNum();
		if (!m_resampleQueue && !m_pSwrCtx) {
			initResampleCtx(srcSample->getSampleFormat(), srcSampleRate, srcSample->getSampleChannel(), srcSample->getLayout());
		}

		int dstSampleNum = av_rescale_rnd(swr_get_delay(m_pSwrCtx, srcSampleRate) + srcSampleNum, m_sampleRate, srcSampleRate, AV_ROUND_UP);

		auto dstSample = pipeline->pcontext->getAudioSampleAllocater()->allocAudioSampleBuffer(m_smtFormat, m_nChannel, m_sampleRate, dstSampleNum, av_get_default_channel_layout(m_nChannel), nullptr);

		DRAudioSampleData dstSampleData;
		dstSample->getSampleData(dstSampleData);

		DRAudioSampleData srcSampleData;
		srcSample->getSampleData(srcSampleData);

		auto ret = swr_convert(m_pSwrCtx, dstSampleData.data, dstSampleNum, const_cast<const uint8_t**>(srcSampleData.data), srcSampleNum);

		DR_ASSERT(ret >= 0);
		if (ret < 0) {
			DRLOGE("swr_convert fail,ret = %d", ret);
		}

		while (m_resampleQueue->getAvailabilitySampleNum() < ret) {
			m_cond.wait(lk);
		}

		m_resampleQueue->enqueueBuffer((const void**)(dstSampleData.data), ret);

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
					std::unique_lock<std::mutex> lk(m_queueMutex);

					if (m_resampleQueue && m_resampleQueue->getEnqueueSampleNum() > numFramesAvailable) {
						m_resampleQueue->deququeBuffer(reinterpret_cast<void**>(&pData), numFramesAvailable);
						numWrittenFrameNum = numFramesAvailable;
						m_cond.notify_one();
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

	bool DRWindowsAudioRender::initResampleCtx(DRAudioSampleFormat format, int sampleRate, int sampleChannel, int sampleLayout)
	{
		if (!m_resampleQueue) {
			m_resampleQueue = std::make_shared<DRAudioBufferQueue>(1024 * 1024, m_smtFormat, m_nChannel);
		}

		m_pSwrCtx = swr_alloc();
		if (!m_pSwrCtx) {
			DRLOGE("unable to allocate resampler context");
			return false;
		}

		av_opt_set_int(m_pSwrCtx, "in_channel_layout", AV_CH_LAYOUT_STEREO, 0);
		av_opt_set_int(m_pSwrCtx, "in_sample_rate", sampleRate, 0);
		av_opt_set_sample_fmt(m_pSwrCtx, "in_sample_fmt", convertFromDRAudioSampleFmt(format), 0);

		av_opt_set_int(m_pSwrCtx, "out_channel_layout", av_get_default_channel_layout(m_nChannel), 0);
		av_opt_set_int(m_pSwrCtx, "out_sample_rate", m_sampleRate, 0);
		av_opt_set_sample_fmt(m_pSwrCtx, "out_sample_fmt", AV_SAMPLE_FMT_FLT, 0);

		auto ret = swr_init(m_pSwrCtx);

		DR_ASSERT(ret >= 0);

		if (ret < 0) {
			DRLOGE("swr_init fail, ret = %d", ret);
		}

		return m_resampleQueue && m_pSwrCtx;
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
