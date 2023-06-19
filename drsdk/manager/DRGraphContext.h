#ifndef DRSDK_GRAPH_CONTEXT_H
#define DRSDK_GRAPH_CONTEXT_H

#include <atomic>
#include <map>
#include <mutex>
#include "DRBaseThread.h"
#include "DRBaseAllocator.h"
#include "DRBaseSampleAllocator.h"
#include "DRMessage.h"
#include "DROpenGLContext.h"
#include "DRBufferQueue.h"
#include "DRListener.h"


namespace drsdk
{
	enum DRTaskType {
		DRTaskType_VideoDecode,
		DRTaskType_VideoRender,
		DRTaskType_AudioDecode,
		DRTaskType_AudioRender,
		DRTaskType_BusinessCallback,
		DRTaskType_CustomTask,
	};

	class DRGraph;
	struct DRGraphContextInitParam {
		void* hWnd;
		std::shared_ptr<DRGraph> parentGraph = nullptr;
	};

	class DRGraphContext
	{
	public:
		DRGraphContext(const DRGraphContextInitParam &param);

		~DRGraphContext();

		void runAsync(std::any param, std::function<void(std::any)> task, bool isRenderTask = false);

		void runSync(std::any param, std::function<void(std::any)> task, bool isRenderTask = false);

		void runAsync(const std::string& taskName, std::any param, std::function<void(std::any)> task);

		void runAsync(const DRTaskType taskType, std::any param, std::function<void(std::any)> task);

		void pause();

		void stop();

		std::shared_ptr<IDRBaseAllocater> getVideoFrameAllocater(bool isTexAllocater = false);

		std::shared_ptr<IDRBaseSampleAllocator> getAudioSampleAllocater();

		void postMessage(DRMessageType type, std::shared_ptr<DRMsgBaseCbInfo> msg);

		void postSyncMessage(const DRMsgBaseCbInfo& msg);

		std::shared_ptr<DROpenGLContext> getGLContext();

		void addListener(std::shared_ptr<IDRListener> listener);

		void* getHwnd();

	private:
		void processMessage(DRMessageType type, std::shared_ptr<DRMsgBaseCbInfo> msg);

		void _infoGraph(std::shared_ptr<DRMsgBaseCbInfo> msg);

		void _errorGraph(std::shared_ptr<DRMsgBaseCbInfo> msg);

		void _notifyGraph(std::shared_ptr<DRMsgBaseCbInfo> msg);

	private:
		std::shared_ptr<IDRBaseThread> m_pTaskThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pRenderThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pAudioPlayThread = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameMemAllocater = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameTexAllocater = nullptr;
		std::shared_ptr<IDRBaseSampleAllocator> m_pAudioSampleAllocater = nullptr;
		std::atomic_bool m_bStop = { false };
		std::weak_ptr<DRGraph> m_pCurrentGraph;
		std::shared_ptr<DROpenGLContext> m_glContext = nullptr;
		std::list<std::shared_ptr<IDRListener>> m_listeners;
		std::mutex m_ctxMtx;

		void* m_hWnd = nullptr;
	};
}

#endif // DRSDK_GRAPH_CONTEXT_H