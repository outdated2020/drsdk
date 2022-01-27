#ifndef DR_BASE_PIPELINE
#define DR_BASE_PIPELINE

#include "DRVideoFrame.h"

namespace drsdk {
	class DRBasePipeline
	{
	public:
		DRBasePipeline() {};
		virtual ~DRBasePipeline() {};

		int64_t getMediaTime();

	public:
		std::shared_ptr<DRVideoFrame> frame;

	};
}

#endif // !DR_BASE_PIPELINE
