#ifndef DR_BASE_PIPELINE
#define DR_BASE_PIPELINE

#include "DRBaseVideoFrame.h"
#include "DRBaseAllocater.h"

namespace drsdk {
	class IDRBasePipeline
	{
	public:
		IDRBasePipeline() {};
		virtual ~IDRBasePipeline() {};

		virtual int64_t getMediaTime() const = 0;

	public:
		std::shared_ptr<IDRVideoFrame> srcFrame;
		int64_t flag = 0;
		int64_t msg = 0;

	};
}

#endif // !DR_BASE_PIPELINE
