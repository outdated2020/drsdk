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
			m_thredName = param->threadName;
		};
		virtual ~DRTaskThread() {
			stop();
		};
	
		virtual void initThreadContext() override
		{
			
		}

		virtual void block() {
			this->initThreadContext();

			std::unique_lock<std::mutex> lck(m_threadMtx);
			while (!m_bStop) {
				m_cv.wait(lck);

				while (m_taskQueue.size()) {
					m_taskMtx.lock();
					auto task = m_taskQueue.front();
					m_taskQueue.pop();
					m_taskMtx.unlock();
					if (task) {
						task();
					}
				}
			}
		}
		
		virtual void start() {
			for (int i = 0; i < m_threadNum; i++) {
				m_threads.emplace_back(std::thread(&IDRBaseThread::block, this));
			}
		}

		virtual void stop() {
			m_bStop = true;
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
