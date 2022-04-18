#ifndef DRSDK_GRAPH_CONTEXT_H
#define DRSDK_GRAPH_CONTEXT_H

#include <atomic>

#include "DRBaseThread.h"
#include "DRBaseAllocator.h"

namespace drsdk
{
	class DRGraphContext
	{
	public:
		DRGraphContext(void* hWnd);

		~DRGraphContext();

		void runAsync(std::function<void(std::any)> task, std::any param, bool isRenderTask = false);

		void runSync(std::function<void(std::any)> task, std::any param, bool isRenderTask = false);

		void stop();

		std::shared_ptr<IDRBaseAllocater> getVideoFrameAllocater(bool isTexAllocater = false);

	private:
		std::shared_ptr<IDRBaseThread> m_pTaskThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pRenderThread = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameMemAllocater = nullptr;
		std::shared_ptr<IDRBaseAllocater> m_pVideoFrameTexAllocater = nullptr;
		std::atomic_bool m_bStop = { false };
	};
}

#endif // DRSDK_GRAPH_CONTEXT_H