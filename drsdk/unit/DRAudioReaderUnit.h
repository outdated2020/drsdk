#ifndef DRSDK_AUDIO_READER_UNIT
#define DRSDK_AUDIO_READER_UNIT

#include "DRBaseUnit.h"
#include "DRBaseAudioReader.h"

namespace drsdk
{
	class DRAudioReaderUnit : public IDRBaseUnit
	{
	public:
		DRAudioReaderUnit(std::shared_ptr<DRGraphContext> graphContext);

		~DRAudioReaderUnit();

		DRResult init() override;

		DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;

		//DRResult postMessage(const DRMessage& msg) override;

		DRResult run() override;

		DRResult stop() override;

	private:
		std::shared_ptr<IDRBaseAudioReader> m_pReader = nullptr;
	};
}

#endif //DRSDK_AUDIO_READER_UNIT