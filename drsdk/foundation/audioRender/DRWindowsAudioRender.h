#ifndef DRSDK_WINDOWS_AUDIO_RENDER
#define DRSDK_WINDOWS_AUDIO_RENDER

//ref: https://docs.microsoft.com/zh-cn/windows/win32/coreaudio/rendering-a-stream
#include "DRBaseAudioRender.h"
#include "DRBaseAudioSample.h"
#include "DRBufferQueue.h"
extern "C"
{
#include "libswresample/swresample.h"
}
#include <Windows.h>
#include <wrl/client.h>
#include <mmdeviceapi.h>
#include <Audioclient.h>
#include <mutex>
#include <vector>
#include <thread>
#include <queue>
#include <condition_variable>

namespace drsdk
{
	using namespace Microsoft::WRL;

	class DRWindowsAudioRender;
	class DRWASAPINotify : public IMMNotificationClient {
	public:
		DRWASAPINotify(DRWindowsAudioRender);

		STDMETHODIMP_(ULONG) AddRef() {
			return (ULONG)_InterlockedIncrement(&refs);
		}

		STDMETHODIMP_(ULONG) STDMETHODCALLTYPE Release() {
			long val = _InterlockedDecrement(&refs);
			if (val == 0) {
				delete this;
			}
			return (ULONG)val;
		}

		STDMETHODIMP QueryInterface(REFIID riid, void** ptr)
		{
			if (riid == IID_IUnknown) {
				*ptr = (IUnknown*)this;
			}
			else if (riid == __uuidof(IMMNotificationClient)) {
				*ptr = (IMMNotificationClient*)this;
			}
			else {
				*ptr = nullptr;
				return E_NOINTERFACE;
			}

			_InterlockedIncrement(&refs);
			return S_OK;
		}

		STDMETHODIMP OnDefaultDeviceChanged(EDataFlow flow, ERole role,
			LPCWSTR id);

		STDMETHODIMP OnDeviceAdded(LPCWSTR) { return S_OK; }
		STDMETHODIMP OnDeviceRemoved(LPCWSTR) { return S_OK; }
		STDMETHODIMP OnDeviceStateChanged(LPCWSTR, DWORD) { return S_OK; }
		STDMETHODIMP OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY)
		{
			return S_OK;
		}

	private:
		long refs = 0;
		DRWindowsAudioRender* render = nullptr;
	};

	class DRWindowsAudioRender : public IDRBaseAudioRender {
	public:
		DRWindowsAudioRender();

		~DRWindowsAudioRender();

		DRResult init() override;

		DRResult start() override;

		DRResult stop() override;

		virtual DRResult inputSample(std::shared_ptr<DRAudioPipeline> pipeline) override;

		void setDefaultDevice(EDataFlow flow, ERole role, LPCWSTR id);

		void cleanUp();

		void destory();

	private:
		DRResult resampleAndEnqueue(const std::shared_ptr<DRAudioPipeline> pipeline);

		void renderAudioThread();

		bool initResampleCtx(DRAudioSampleFormat format, int sampleRate, int sampleChannel,  int sampleLayout);

	private:
		ComPtr<IMMDeviceEnumerator> m_pEnumer = nullptr;
		ComPtr<IMMDevice> m_pDevice = nullptr;
		ComPtr<IAudioClient> m_pAudioClient = nullptr;
		ComPtr<IAudioRenderClient> m_pRenderClient = nullptr;

		HANDLE m_hStopEvent = nullptr;
		HANDLE m_hReceiveEvent = nullptr;
		REFERENCE_TIME m_hnsLatency = 0;
		UINT32 m_bufferSize = 0;

		SwrContext* m_pSwrCtx = nullptr;
		std::thread m_renderThread;
		std::mutex m_queueMutex;
		std::condition_variable m_cond;
		std::shared_ptr<IDRAudioSample> m_usingSample = nullptr;
		int64_t m_nOffset = 0; 

		std::shared_ptr<DRAudioBufferQueue> m_resampleQueue = nullptr;
	};
}

#endif //DRSDK_WINDOWS_AUDIO_RENDER