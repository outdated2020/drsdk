#include "DRAudioRenderUnit.h"
#include "DRWindowsAudioRender.h"
#include "DRAudioPipeline.h"
#include "DRUtils.h"

namespace drsdk {
	DRAudioRenderUnit::DRAudioRenderUnit(std::shared_ptr<DRGraphContext> graphContext) : IDRBaseUnit(graphContext)
	{
	}

	DRAudioRenderUnit::~DRAudioRenderUnit()
	{
	}

	DRResult DRAudioRenderUnit::init()
	{
#ifdef WIN32
		m_pRender = std::make_shared<DRWindowsAudioRender>();
#endif

		m_pRender->init();

		return DRR_OK;
	}

	DRResult DRAudioRenderUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
	{
		auto audioPipeline = std::dynamic_pointer_cast<DRAudioPipeline>(pipeline);
		if (m_pRender && audioPipeline) {
			m_pRender->inputSample(audioPipeline);
		}
		return DRR_OK;
	}

	//DRResult DRAudioRenderUnit::postMessage(const DRMessage& msg)
	//{
	//	return DRR_OK;
	//}

	DRResult DRAudioRenderUnit::run()
	{
		RETURN_IF_NULL(m_pRender, DRR_INVALID_STATE);

		m_pRender->start();

		return DRR_OK;
	}

	DRResult DRAudioRenderUnit::stop()
	{
		if (m_pRender) {
			m_pRender->stop();
		}

		return DRR_OK;
	}

	DRResult DRAudioRenderUnit::createRender()
	{
		return DRResult();
	}

}