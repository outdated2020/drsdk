#ifndef DRSDK_AUDIO_READER_UNIT
#define DRSDK_AUDIO_READER_UNIT

#include "DRBaseUnit.h"

namespace drsdk
{
	class DRAudioReaderUnit : public IDRBaseUnit
	{
	public:
		DRAudioReaderUnit();

		~DRAudioReaderUnit();

		DRResult init() override;

		DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;

		DRResult postMessage(const DRMessage& msg) override;

		DRResult run() override;

		DRResult stop() override;

	};
}

#endif //DRSDK_AUDIO_READER_UNIT