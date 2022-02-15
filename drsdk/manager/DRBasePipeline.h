#ifndef DR_BASE_PIPELINE
#define DR_BASE_PIPELINE

#include "DRVideoFrame.h"

namespace drsdk {
	class IDRBasePipeline
	{
	public:
		IDRBasePipeline() {};
		virtual ~IDRBasePipeline() {};

		int64_t getMediaTime();

	public:
		std::shared_ptr<IDRVideoFrame> frame;

	};
}

#endif // !DR_BASE_PIPELINE
