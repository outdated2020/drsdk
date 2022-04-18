#include "DRGraphContext.h"

#include "DRTaskThread.h"
#include "DRGLThread.h"
#include "DROpenGLVideoFrameAllocator.h"

#define SAFE_STOP_AND_DELETE(X) if(X){X->stop(); X = nullptr;}
#define  SAFE_DELETE(X) if(X){X = nullptr;}

namespace drsdk
{

	DRGraphContext::DRGraphContext(void* hWnd)
	{
		//DRTaskThreadInitParam taskInitParm = {};
		//taskInitParm.threadName = "task thread";
		//taskInitParm.threadNum = 2;
		//m_pTaskThread = std::make_shared<DRTaskThread>(&taskInitParm);
		//m_pTaskThread->start();

		DRGLThreadInitParam glInitParam = {};
		glInitParam.threadName = "gl render thread";
		glInitParam.hWnd = hWnd;
		m_pRenderThread = std::make_shared<DRGLThread>(&glInitParam);
		m_pRenderThread->start();

		auto texAlloc = std::make_shared<DROpenGLVideoFrameAllocator>();
		m_pVideoFrameTexAllocater = std::dynamic_pointer_cast<IDRBaseAllocater>(texAlloc);
	}

	DRGraphContext::~DRGraphContext()
	{
		SAFE_STOP_AND_DELETE(m_pTaskThread);
		SAFE_STOP_AND_DELETE(m_pRenderThread);
		SAFE_DELETE(m_pVideoFrameMemAllocater);
		SAFE_DELETE(m_pVideoFrameTexAllocater);
	}

	void DRGraphContext::runAsync(std::function<void(std::any)> task, std::any param, bool isRenderTask)
	{
		if (m_bStop) {
			return;
		}

		if (isRenderTask && m_pRenderThread) {
			m_pRenderThread->runAsync(task, param);
		}
		else if (!isRenderTask && m_pTaskThread) {
			m_pTaskThread->runAsync(task, param);
		}
	}

	void DRGraphContext::runSync(std::function<void(std::any)> task, std::any param, bool isRenderTask)
	{
	}

	void DRGraphContext::stop()
	{
		m_bStop = true;

		if (m_pTaskThread) {
			m_pTaskThread->stop();
		}

		if (m_pRenderThread) {
			m_pRenderThread->stop();
		}
	}

	std::shared_ptr<IDRBaseAllocater> DRGraphContext::getVideoFrameAllocater(bool isTexAllocater)
	{
		return isTexAllocater ? m_pVideoFrameTexAllocater : m_pVideoFrameMemAllocater;
	}

}