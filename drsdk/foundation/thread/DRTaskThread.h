#ifndef DRSDK_TASK_THREAD_H
#define DRSDK_TASK_THREAD_H

#include "DRBaseThread.h"

namespace drsdk
{
	struct DRTaskThreadInitParam :public IDRBaseThreadInitParam {
		int threadNum = 1;
	};

	class DRTaskThread : public IDRBaseThread
	{
	public:
		DRTaskThread(IDRBaseThreadInitParam *param) : IDRBaseThread(param){
			auto p = static_cast<DRTaskThreadInitParam*>(param);
			m_threadNum = p->threadNum;
		};
		virtual ~DRTaskThread() {
			stop();
		};
	
		virtual void initThreadContext() override
		{
			tracy::SetThreadName("Task Thread");
		}
		
		virtual void start() {
			for (int i = 0; i < m_threadNum; i++) {
				m_threads.emplace_back(std::thread(&IDRBaseThread::block, this));
			}
		}

		virtual void stop() {
			if (m_bStop) {
				return;
			}

			auto block = [&](std::any) {
				std::lock_guard<decltype(m_taskMtx)> locker(m_taskMtx);
				while (!m_taskQueue.empty()) {
					m_taskQueue.pop();
				}

				m_bStop = true;
			};

			this->runSync(nullptr, block);

			m_cv.notify_all();

			for (auto& thread_ : m_threads) {
				if (thread_.joinable()) {
					thread_.join();
				}
			}
		}

	public:
		int m_threadNum;
		std::vector<std::thread> m_threads;

	};
}

#endif // !DRSDK_TASK_THREAD_H
