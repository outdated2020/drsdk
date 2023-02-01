#include <memory>
#include "DRRenderUnit.h"
#include "DROpenGLTextureUpLinkRender.h"
#include "DRVideoPipeline.h"
#include "DROpenGLShaderCode.h"
#include "DROpenGLRGBARender.h"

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
		if (!m_pRender) {
			m_pRender = std::make_shared<DROpenGLTextureUpLinkRender>();
		}

		if (!m_pDisplayRender) {
			m_pDisplayRender = std::make_shared<DROpenGLRGBARender>();
		}

		//std::shared_ptr<IDRVideoFrame> resultFrame = allocator->allocVideoFrameBuffer(DRPIXFMT_RGBA, videoPipeline->frame->getFrameSize(), nullptr);
		std::shared_ptr<IDRVideoFrame> resultFrame = allocator->allocVideoFrameBuffer(DRPIXFMT_RGBA, DRSizei(1920, 1080), nullptr);

		m_pRender->renderTextureEx(videoPipeline->frame, resultFrame, videoPipeline->pcontext);

		videoPipeline->pcontext->getGLContext()->resize();
		//glViewport(0, 0, 1920, 1080);

		m_pDisplayRender->renderTexture(resultFrame, nullptr, videoPipeline->pcontext->getVideoFrameAllocater(true));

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