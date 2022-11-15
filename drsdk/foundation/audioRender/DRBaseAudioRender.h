#ifndef DRSDK_BASE_AUDIO_RENDER
#define DRSDK_BASE_AUDIO_RENDER

#include "DRBasicDef.h"
#include "DRBaseAllocator.h"
#include "DRAudioPipeline.h"
#include "DRDecoderBasicDef.h"

namespace drsdk
{
	class IDRBaseAudioRender
	{
	public:
		IDRBaseAudioRender() {};
		virtual ~IDRBaseAudioRender() {};

		virtual DRResult init() = 0;

		virtual DRResult start() = 0;

		virtual DRResult stop() = 0;

		virtual DRResult inputSample(std::shared_ptr<DRAudioPipeline> pipeline) = 0;

	public:
		int m_sampleRate = 48000;
		int m_nChannel = 2;
		DRAudioSampleFormat m_smtFormat = DRAUDIO_SAMPLE_NONE;
		DRAudioSampleFormat m_format = DRAUDIO_SAMPLE_FLTP;
	};
}

#endif //DRSDK_BASE_AUDIO_RENDER