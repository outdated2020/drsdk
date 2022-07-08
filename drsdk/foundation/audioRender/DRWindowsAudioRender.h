#ifndef DRSDK_WINDOWS_AUDIO_RENDER
#define DRSDK_WINDOWS_AUDIO_RENDER

//ref: https://docs.microsoft.com/zh-cn/windows/win32/coreaudio/rendering-a-stream
#include "DRBaseAudioRender.h"
extern "C"
{
#include "libswresample/swresample.h"
}
#include <windows.h>
#include <mmdeviceapi.h>
#include <Audioclient.h>
#include <queue>
#include <thread>

namespace drsdk
{
	class DRWindowsAudioRender : public IDRBaseAudioRender
	{
	public:
		DRWindowsAudioRender();

		~DRWindowsAudioRender();

		DRResult init() override;

		DRResult renderSample(std::shared_ptr<IDRAudioSample> samples) override;

	private:
		DRResult resampleAndEnqueue(const std::shared_ptr<IDRAudioSample>& samples);

	private:
		SwrContext* m_pRwrCtx = nullptr;
		std::queue<std::shared_ptr<IDRAudioSample>> m_qSamples;
		std::thread m_renderThread;
	};
}

#endif //DRSDK_WINDOWS_AUDIO_RENDER