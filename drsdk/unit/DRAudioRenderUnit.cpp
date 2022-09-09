#include "DRAudioRenderUnit.h"
#include "DRWindowsAudioRender.h"

namespace drsdk {
	DUAudioRenderUnit::DUAudioRenderUnit()
	{
	}
	DUAudioRenderUnit::~DUAudioRenderUnit()
	{
	}

	DRResult DUAudioRenderUnit::init()
	{
#ifdef WIN32
		m_pRender = std::make_shared<DRWindowsAudioRender>();
#endif
		return DRR_OK;
	}

	DRResult DUAudioRenderUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
	{
		return DRR_OK;
	}

	DRResult DUAudioRenderUnit::postMessage(const DRMessage& msg)
	{
		return DRR_OK;
	}

	DRResult DUAudioRenderUnit::run()
	{
		return DRR_OK;
	}

	DRResult DUAudioRenderUnit::stop()
	{
		return DRR_OK;
	}

	DRResult DUAudioRenderUnit::createRender()
	{
		return DRResult();
	}

}