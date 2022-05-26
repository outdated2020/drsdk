#include <memory>
#include "DRRenderUnit.h"
#include "DROpenGLTextureUpLinkRender.h"
#include "DRVideoPipeline.h"
#include "DROpenGLShaderCode.h"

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
			m_pRender = std::make_shared<DROpenGLTextureUpLinkRender>();
			//m_pRender->init(pYuv420ToRgbaVertexShader.c_str(), pYuv420ToRgbaFragmentShader.c_str());
			//m_pRender->init(pNV12ToRgbaVertexShader.c_str(), pNV12ToRgbaFragmentShader.c_str());
		}

		std::shared_ptr<IDRVideoFrame> resultFrame = nullptr;
		m_pRender->renderTexture(videoPipeline->frame, resultFrame, allocator);

		videoPipeline->pcontext->getGLContext()->swapBuffer();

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