#include "DRVideoReaderUnit.h"

using namespace drsdk;

DRVideoReaderUnit::DRVideoReaderUnit()
{
}

DRVideoReaderUnit::~DRVideoReaderUnit()
{
}

DRResult DRVideoReaderUnit::init()
{
	return DRR_OK;
}

DRResult DRVideoReaderUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
{
	if (m_pReader == nullptr) {
		
	}
	return DRR_OK;
}

DRResult DRVideoReaderUnit::postMessage(const DRMessage& msg)
{
	return DRR_OK;
}

DRResult DRVideoReaderUnit::run()
{
	return DRR_OK;
}

DRResult DRVideoReaderUnit::stop()
{
	return DRR_OK;
}
