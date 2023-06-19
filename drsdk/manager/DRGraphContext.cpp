#include "DRGraphContext.h"

#include "DRTaskThread.h"
#include "DRGLThread.h"
#include "DROpenGLVideoFrameAllocator.h"
#include "DRAudioSampleAllocator.h"
#include "DRGraph.h"
#include "DROpenGLContext.h"
#include "DRAudioSampleAllocator.h"
#include "DRLog.h"
#include "DRMsgDef.h"
#include "DROpenGLShaderFactory.h"

#define SAFE_STOP_AND_DELETE(X) if(X){X->stop(); X = nullptr;}
#define  SAFE_DELETE(X) if(X){X = nullptr;}

namespace drsdk
{

	DRGraphContext::DRGraphContext(const DRGraphContextInitParam& param)
	{
		m_glContext = std::make_shared<DROpenGLContext>(param.hWnd);

		DRTaskThreadInitParam taskInitParm{};
		taskInitParm.threadName = "task thread";
		taskInitParm.threadNum = 2;
		m_pTaskThread = std::make_shared<DRTaskThread>(&taskInitParm);
		m_pTaskThread->start();

		DRGLThreadInitParam glInitParam{};
		glInitParam.threadName = "gl render thread";
		glInitParam.glContext = m_glContext;
		m_pRenderThread = std::make_shared<DRGLThread>(&glInitParam);
		m_pRenderThread->start();

		DRTaskThreadInitParam audioDecodeTaskParam{};
		audioDecodeTaskParam.threadName = "audio decode thread";
		audioDecodeTaskParam.threadNum = 1;
		m_pAudioPlayThread = std::make_shared<DRTaskThread>(&audioDecodeTaskParam);
		m_pAudioPlayThread->start();

		auto texAlloc = std::make_shared<DROpenGLVideoFrameAllocator>();
		m_pVideoFrameTexAllocater = std::dynamic_pointer_cast<IDRBaseAllocater>(texAlloc);

		auto sampleAlloc = std::make_shared<DRAudioSampleAllocator>();
		m_pAudioSampleAllocater = std::dynamic_pointer_cast<IDRBaseSampleAllocator>(sampleAlloc);

		//m_pCurrentGraph = param.parentGraph;

		m_hWnd = param.hWnd;
	}

	DRGraphContext::~DRGraphContext()
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		SAFE_STOP_AND_DELETE(m_pTaskThread);
		SAFE_STOP_AND_DELETE(m_pRenderThread);
		SAFE_STOP_AND_DELETE(m_pAudioPlayThread);
		SAFE_DELETE(m_pVideoFrameMemAllocater);
		SAFE_DELETE(m_pVideoFrameTexAllocater);
		SAFE_DELETE(m_pAudioSampleAllocater);
	}

	void DRGraphContext::runAsync(std::any param, std::function<void(std::any)> task, bool isRenderTask)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		if (m_bStop) {
			return;
		}

		if (isRenderTask && m_pRenderThread) {
			m_pRenderThread->runAsync(param, task);
		}
		else if (!isRenderTask && m_pTaskThread) {
			m_pTaskThread->runAsync(param, task);
		}
	}

	void DRGraphContext::runSync(std::any param, std::function<void(std::any)> task, bool isRenderTask)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		if (isRenderTask && m_pRenderThread) {
			m_pRenderThread->runSync(param, task);
		}
		else if (!isRenderTask && m_pTaskThread) {
			m_pTaskThread->runSync(param, task);
		}
	}

	void DRGraphContext::runAsync(const std::string& taskName, std::any param, std::function<void(std::any)> task)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		if (m_pAudioPlayThread) {
			m_pAudioPlayThread->runAsync(param, task);
		}
	}

	void DRGraphContext::runAsync(const DRTaskType taskType, std::any param, std::function<void(std::any)> task)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		if (m_bStop) {
			return;
		}

		switch (taskType)
		{
		case DRTaskType_VideoDecode:
			m_pTaskThread->runAsync(param, task);
			break;
		case DRTaskType_VideoRender:
			m_pRenderThread->runAsync(param, task);
			break;
		case DRTaskType_AudioDecode:
			m_pAudioPlayThread->runAsync(param, task);
			break;
		default:
			break;
		}
	}

	void DRGraphContext::pause()
	{
		if (m_pTaskThread) {
			m_pTaskThread->clear();
		}

		if (m_pRenderThread) {
			m_pRenderThread->clear();
		}

		if (m_pAudioPlayThread) {
			m_pAudioPlayThread->clear();
		}
	}

	void DRGraphContext::stop()
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		m_bStop = true;

		//m_pCurrentGraph->stop();

		if (m_pTaskThread) {
			m_pTaskThread->stop();
		}

		if (m_pRenderThread) {

			//m_pRenderThread->clear();

			if (m_pVideoFrameTexAllocater) {
				m_pRenderThread->runSync(nullptr, [this](std::any) {
					m_pVideoFrameTexAllocater->clearVideoFrames();
					DROpenGLShaderFactory::clear();
					});
			}

			m_glContext = nullptr;

			m_pRenderThread->stop();
		}

		if (m_pAudioPlayThread) {
			m_pAudioPlayThread->stop();
		}
	}

	std::shared_ptr<IDRBaseAllocater> DRGraphContext::getVideoFrameAllocater(bool isTexAllocater)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		return isTexAllocater ? m_pVideoFrameTexAllocater : m_pVideoFrameMemAllocater;
	}

	void DRGraphContext::postMessage(DRMessageType type, std::shared_ptr<DRMsgBaseCbInfo> msg)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		if (m_pTaskThread) {
			m_pTaskThread->runAsync(std::make_pair(type, msg), [this](std::any args) {
				if (args.has_value()) {
					auto msgPair = std::any_cast<std::pair<DRMessageType, std::shared_ptr<DRMsgBaseCbInfo>>>(args);
					processMessage(msgPair.first, msgPair.second);
				}
				});
		}
	}

	void DRGraphContext::processMessage(DRMessageType type, std::shared_ptr<DRMsgBaseCbInfo> msg)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		using msgCallback = void (DRGraphContext::*)(std::shared_ptr<DRMsgBaseCbInfo>);
		
		static std::map<DRMessageType, msgCallback> msgMap = { 
			{DR_MSG_INFO, &DRGraphContext::_infoGraph},
			{DR_MSG_ERROR, &DRGraphContext::_errorGraph},
			{DR_MSG_NOTIFY, &DRGraphContext::_notifyGraph} };

		auto iter = msgMap.find(type);
		if (iter != msgMap.end()) {
			(this->*(iter->second))(msg);
		}
	}

	std::shared_ptr<IDRBaseSampleAllocator> DRGraphContext::getAudioSampleAllocater()
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		return m_pAudioSampleAllocater;
	}

	std::shared_ptr<DROpenGLContext> DRGraphContext::getGLContext()
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		return m_glContext;
	}

	void DRGraphContext::addListener(std::shared_ptr<IDRListener> listener)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);

		m_listeners.push_back(listener);
	}

	void* DRGraphContext::getHwnd()
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);
		return m_hWnd;
	}

	void DRGraphContext::_infoGraph(std::shared_ptr<DRMsgBaseCbInfo> msg)
	{
		if (msg->type == DRMsgCbType::DRMsgCbType_VideoEof) {
			if (auto graph = m_pCurrentGraph.lock()) {
				graph->stop();
			}
		}

		if (msg->type == DRMsgCbType::DRMsgCbType_VideoDisplay) {
			auto displayMsg = std::reinterpret_pointer_cast<DRMsgVideoDisplayCbInfo>(msg);
			DRLOGI("display time: %lld", displayMsg->mediaTime);
		}

		for (auto listener : m_listeners) {
			listener->onInfo(msg);
		}
	}

	void DRGraphContext::_errorGraph(std::shared_ptr<DRMsgBaseCbInfo> msg)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);
	}

	void DRGraphContext::_notifyGraph(std::shared_ptr<DRMsgBaseCbInfo> msg)
	{
		std::lock_guard<std::mutex> locker(m_ctxMtx);
	}

}