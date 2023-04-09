#ifndef DRSDK_VIDEO_READER_UNIT
#define DRSDK_VIDEO_READER_UNIT

#include "DRBaseUnit.h"
#include "DRBaseVideoReader.h"

namespace drsdk
{
	class DRVideoReaderUnit : public IDRBaseUnit
	{
	public:
		DRVideoReaderUnit(std::shared_ptr<DRGraphContext> graphContext);
		~DRVideoReaderUnit();

		virtual DRResult init() override;


		virtual DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;


		//virtual DRResult postMessage(const DRMessage& msg) override;


		virtual DRResult run() override;


		virtual DRResult stop() override;

	private:
		//第一期先做成第一个reader的形式，后面改成多个
		std::shared_ptr<IDRBaseVideoReader> m_pReader;
	};
}

#endif // DRSDK_VIDEO_READER_UNIT