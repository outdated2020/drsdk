#ifndef DRSDK_BASE_AUDIO_FRAME
#define DRSDK_BASE_AUDIO_FRAME

#include "DRBaseAllocator.h"

namespace drsdk
{
	struct DRAudioFrameParam {
		DRAudioSampleFormat fmt = DRAUDIO_SAMPLE_NONE;
		int sampleNum = 0;
		std::shared_ptr<IDRBaseAllocater> allocator = nullptr;
	};

	struct DRAudioBuffer {
		uint8_t* data[8] = { nullptr };
		int linesize[8] = { 0 };
	};

	class IDRBaseAudioFrame
	{
	public:
		IDRBaseAudioFrame();

		virtual ~IDRBaseAudioFrame()

		virtual DRResult getAudioBuffer(DRAudioBuffer& buffer) = 0;

		virtual int64_t getMediaTime() const { return m_mediaTime; };

		virtual int64_t getSampleNum() const { return m_sampleNum; };

		virtual DRAudioSampleFormat getSampleFormat() const { return m_sampleFmt; };

	private:
		DRAudioSampleFormat m_sampleFmt = DRAUDIO_SAMPLE_NONE;
		int64_t m_mediaTime = 0;
		int64_t m_sampleNum = 0;

		std::shared_ptr<IDRBaseAllocater> m_pAllocator = nullptr;
	};
}

#endif //DRSDK_BASE_AUDIO_FRAME