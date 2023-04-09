#ifndef DRSDK_VIDEO_THREAD_CONVERT_UNIT
#define DRSDK_VIDEO_THREAD_CONVERT_UNIT

#include "DRBaseUnit.h"

namespace drsdk {
	class DRVideoThreadConvertUnit : public IDRBaseUnit {
	public:
		DRVideoThreadConvertUnit() = default;
		~DRVideoThreadConvertUnit() = default;

		virtual DRResult init() override;

		virtual DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;

		//virtual DRResult postMessage(const DRMessage& msg) override;

		virtual DRResult run() override;

		virtual DRResult stop() override;

	};
}

#endif //DRSDK_VIDEO_THREAD_CONVERT_UNIT