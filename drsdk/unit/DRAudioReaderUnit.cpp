#include "DRAudioReaderUnit.h"
#include "DRAudioStreamReader.h"
#include "DRAudioPipeline.h"
#include "DRUtils.h"

namespace drsdk
{
	DRAudioReaderUnit::DRAudioReaderUnit(std::shared_ptr<DRGraphContext> graphContext): IDRBaseUnit(graphContext)
	{
	}
	DRAudioReaderUnit::~DRAudioReaderUnit()
	{
	}
	DRResult DRAudioReaderUnit::init()
	{
		return DRR_OK;
	}

	DRResult DRAudioReaderUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
	{
		if (!pipeline) {
			return DRR_INVALID_PARAM;
		}

		auto audioPipeline = std::dynamic_pointer_cast<DRAudioPipeline>(pipeline);
		RETURN_IF_NULL(audioPipeline, DRR_INVALID_PARAM);

		if (!m_pReader) {
			m_pReader = std::make_shared<DRAudioStreamReader>();
			m_pReader->open(audioPipeline->clips[0]);
		}

		std::shared_ptr<IDRAudioSample> sample;
		auto ret = m_pReader->getNextSample(sample);
		if (ret == DRR_OK && sample) {
			audioPipeline->sample = sample;
		}
		else {
			//DRMessage msg;
			//msg.type = DR_MSG_INFO;
			//msg.title = "DR_MSG_STREAM_EOF";
			//audioPipeline->pcontext->postMessage(msg);
			//return DRR_STREAM_EOF;
		}

		return DRR_OK;
	}

	//DRResult DRAudioReaderUnit::postMessage(const DRMessage& msg)
	//{
	//	return DRR_OK;
	//}

	DRResult DRAudioReaderUnit::run()
	{
		return DRR_OK;
	}

	DRResult DRAudioReaderUnit::stop()
	{
		return DRR_OK;
	}
}
