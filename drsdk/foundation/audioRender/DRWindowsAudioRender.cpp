#include "DRWindowsAudioRender.h"
#include "DRUtils.h"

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
	}

	DRResult DRWindowsAudioRender::init()
	{
		if (m_pRenderClient) {
			DRLOGW("Already init!");
			return DRR_OK;
		}

		auto hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

		DR_ASSERT(hr == S_OK);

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


		CoUninitialize();
		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::start()
	{
		DR_ASSERT(m_pAudioClient != nullptr);

		if (!m_pAudioClient) {
			return DRR_INVALID_STATE;
		}

		auto hr = m_pAudioClient->Start();

		if (hr != S_OK) {
			DRLOGW("IAudioClient start failed, ret = %d", hr);
			return DRR_INVALID_STATE;
		}

		return DRR_OK;
	}

	DRResult DRWindowsAudioRender::inputSample(std::shared_ptr<IDRAudioSample> samples)
	{
		m_sampleQueue.push(samples);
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
		if (m_pAudioClient && m_pRenderClient) {
			m_pAudioClient->Stop();
		}
		
		SAFE_RELEASE(m_pRenderClient);
		SAFE_RELEASE(m_pAudioClient);
		SAFE_RELEASE(m_pDevice);
		SAFE_RELEASE(m_pCollecter);
		SAFE_RELEASE(m_pEnumer);
	}

	DRResult DRWindowsAudioRender::resampleAndEnqueue(const std::shared_ptr<IDRAudioSample>& samples)
	{
		return DRResult();
	}

	void DRWindowsAudioRender::renderAudioThread()
	{
		const HANDLE signals[2] = { m_hReceiveEvent, m_hStopEvent };

		HRESULT hr = S_OK;
		UINT32 numFramesPadding = 0;
		UINT32 numFramesAvailable = 0;

		while (true) {
			hr = WaitForMultipleObjects(2, signals, false, 100);
			if (hr == WAIT_OBJECT_0) {
				hr = m_pAudioClient->GetCurrentPadding(&numFramesPadding);
				numFramesAvailable = m_bufferSize - numFramesPadding;
				BYTE* pData = nullptr;
				hr = m_pRenderClient->GetBuffer(numFramesAvailable, &pData);
				DWORD flag = 0;
				{
					std::lock_guard<std::mutex> lk(m_queueMutex);
					if()
				}
				
				hr = m_pRenderClient->ReleaseBuffer(numFramesAvailable, flag);
			}
		}
	}

	DRResult DRWindowsAudioRender::stop()
	{
		if (!m_pAudioClient) {
			return DRR_INVALID_STATE;
		}

		SetEvent(m_hStopEvent);

		auto hr = m_pAudioClient->Stop();

		if (hr != S_OK) {
			DRLOGW("IAudioClient stop failed, ret = %d", hr);
			return DRR_INVALID_STATE;
		}

		return DRR_OK;
	}

	
}
