#ifndef DR_BASE_PIPELINE
#define DR_BASE_PIPELINE

#include "DRBaseVideoFrame.h"

namespace drsdk {
	class IDRBasePipeline
	{
	public:
		IDRBasePipeline() {};
		virtual ~IDRBasePipeline() {};

		virtual int64_t getMediaTime() const = 0;

	public:
		std::shared_ptr<IDRVideoFrame> frame;

	};
}

#endif // !DR_BASE_PIPELINE
