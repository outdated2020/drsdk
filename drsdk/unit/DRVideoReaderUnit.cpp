#include "DRVideoReaderUnit.h"
#include "DRVideoPipeline.h"
#include "DRStreamReader.h"
#include "tracy/Tracy.hpp"

using namespace drsdk;

DRVideoReaderUnit::DRVideoReaderUnit(std::shared_ptr<DRGraphContext> graphContext) : IDRBaseUnit(graphContext)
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
	ZoneScopedN(__FUNCSIG__);

	if (!pipeline) {
		return DRR_INVALID_PARAM;
	}

	auto videoPipeline = std::dynamic_pointer_cast<DRVideoPipeline>(pipeline);
	if (!videoPipeline) {
		return DRR_INVALID_PARAM;
	}

	if (!m_pReader) {
		auto reader = std::make_shared<DRStreamReader>();
		reader->setHwnd(m_graphContext.lock()->getHwnd());
		m_pReader = reader;
		m_pReader->open(videoPipeline->clips[0]);
	}

	std::shared_ptr<IDRVideoFrame> frame;
	auto ret = m_pReader->getNextFrame(frame);
	if (ret == DRR_OK && frame) {
		videoPipeline->frame = frame;
	}
	else {
		//DRMessage msg;
		//msg.type = DR_MSG_INFO;
		//msg.title = "DR_MSG_STREAM_EOF";
		//videoPipeline->pcontext->postMessage(msg);
		//return DRR_STREAM_EOF;
	}

	return DRR_OK;
}

//DRResult DRVideoReaderUnit::postMessage(const DRMessage& msg)
//{
//	return DRR_OK;
//}

DRResult DRVideoReaderUnit::run()
{
	return DRR_OK;
}

DRResult DRVideoReaderUnit::stop()
{
	return DRR_OK;
}
