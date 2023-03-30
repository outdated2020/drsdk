#ifndef DRSDK_GRAPH_CONTEXT_H
#define DRSDK_GRAPH_CONTEXT_H

#include <atomic>
#include <map>
#include "DRBaseThread.h"
#include "DRBaseAllocator.h"
#include "DRBaseSampleAllocator.h"
#include "DRMessage.h"
#include "DROpenGLContext.h"
#include "DRBufferQueue.h"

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
		DRGraph* parentGraph;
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

		void stop();

		std::shared_ptr<IDRBaseAllocater> getVideoFrameAllocater(bool isTexAllocater = false);

		std::shared_ptr<IDRBaseSampleAllocator> getAudioSampleAllocater();

		void postMessage(const DRMessage& msg);

		void postSyncMessage(const DRMessage& msg);

		std::shared_ptr<DROpenGLContext> getGLContext() const;

	private:
		void processMessage(const DRMessage& msg);

		void _infoGraph(const DRMessage& msg);

		void _errorGraph(const DRMessage& msg);

		void _notifyGraph(const DRMessage& msg);

	private:
		std::shared_ptr<IDRBaseThread> m_pTaskThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pRenderThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pAudioPlayThread = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameMemAllocater = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameTexAllocater = nullptr;
		std::shared_ptr<IDRBaseSampleAllocator> m_pAudioSampleAllocater = nullptr;
		std::atomic_bool m_bStop = { false };
		DRGraph* m_pCurrentGraph = nullptr;
		std::shared_ptr<DROpenGLContext> m_glContext = nullptr;
	};
}

#endif // DRSDK_GRAPH_CONTEXT_H