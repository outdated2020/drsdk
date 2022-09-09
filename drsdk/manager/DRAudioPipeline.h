#ifndef DRSDK_AUDIO_PIPELINE
#define DRSDK_AUDIO_PIPELINE

#include "DRBasePipeline.h"
#include "DRGraphContext.h"
#include "DRBaseAudioSample.h"

namespace drsdk {
	class DRAudioPipeline : public IDRBasePipeline
	{
	public:
		DRAudioPipeline() {};
		virtual ~DRAudioPipeline() {};
		
	public:
		std::shared_ptr<IDRAudioSample> sample = nullptr;
		std::shared_ptr<DRGraphContext> pcontext = nullptr;
		std::vector<std::string> clips;
	};
}

#endif DRSDK_AUDIO_PIPELINE