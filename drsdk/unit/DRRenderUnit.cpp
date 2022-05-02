#include <memory>
#include "DRRenderUnit.h"
#include "DROpenGLRender.h"
#include "DRVideoPipeline.h"
#include "DRYuv420ToRgbaShader.h"

namespace drsdk
{
	DRRenderUnit::DRRenderUnit()
	{
	}
	DRRenderUnit::~DRRenderUnit()
	{
	}
	DRResult DRRenderUnit::init()
	{
		return DRResult();
	}

	DRResult DRRenderUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
	{
		auto videoPipeline = std::dynamic_pointer_cast<DRVideoPipeline>(pipeline);

		if (videoPipeline && !videoPipeline->frame) {
			return DRR_INVALID_PARAM;
		}

		auto allocator = videoPipeline->pcontext->getVideoFrameAllocater(true);

		//后续优化，根据不同类型的frame初始化render
		if (!m_pRender && allocator) {
			m_pRender = std::make_shared<DROpenGLRender>(allocator);
			m_pRender->init(pYuv420ToRgbaVertexShader.c_str(), pYuv420ToRgbaFragmentShader.c_str());
		}

		std::shared_ptr<IDRVideoFrame> resultFrame = nullptr;
		m_pRender->renderTexutre(videoPipeline->frame, resultFrame);

		return DRResult();
	}

	DRResult DRRenderUnit::postMessage(const DRMessage& msg)
	{
		return DRResult();
	}

	DRResult DRRenderUnit::run()
	{
		return DRResult();
	}

	DRResult DRRenderUnit::stop()
	{
		return DRResult();
	}
}