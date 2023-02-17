#include <memory>
#include <chrono>
#include "DRRenderUnit.h"
#include "DROpenGLTextureUpLinkRender.h"
#include "DRVideoPipeline.h"
#include "DROpenGLShaderCode.h"
#include "DROpenGLRGBARender.h"
#include "DRLog.h"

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

		m_pDisplayRender->renderTexture(resultFrame, nullptr, videoPipeline->pcontext->getVideoFrameAllocater(true));

		auto renderTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();

		if (m_lastFrameDisplayTime != -1) {
			auto sleepTime = std::chrono::microseconds(resultFrame->getMediaTime() - m_lastFrameMediaTime - (renderTime - m_lastFrameDisplayTime) - (m_lastFrameDisplayTime - m_lastFrameReadyTime));
			DRLOGW("media duration=%lld, duration=%lld, sleepTime=%lld", resultFrame->getMediaTime() - m_lastFrameMediaTime, renderTime - m_lastFrameDisplayTime, sleepTime.count());
			std::this_thread::sleep_for(sleepTime);
		}

		m_lastFrameReadyTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();

		videoPipeline->pcontext->getGLContext()->swapBuffer();

		videoPipeline->pcontext->getGLContext()->finish();

		m_lastFrameDisplayTime = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count();

		m_lastFrameMediaTime = resultFrame->getMediaTime();

		m_lastFrameRenderTime = renderTime;
		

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