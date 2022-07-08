#ifndef DRSDK_BASE_AUDIO_RENDER
#define DRSDK_BASE_AUDIO_RENDER

#include "DRBasicDef.h"
#include "DRBaseAllocator.h"
#include "DRBaseAudioSample.h"

namespace drsdk
{
	class IDRBaseAudioRender
	{
	public:
		IDRBaseAudioRender() {};
		virtual ~IDRBaseAudioRender() {};

		virtual DRResult init() = 0;

		virtual DRResult renderSample(std::shared_ptr<IDRAudioSample> samples) = 0;
	};
}

#endif //DRSDK_BASE_AUDIO_RENDER