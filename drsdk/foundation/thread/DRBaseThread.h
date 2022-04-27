#ifndef DRSDK_BASE_THREAD
#define DRSDK_BASE_THREAD

#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <any>

namespace drsdk
{
	struct DRThreadTask
	{
		std::function<void(std::any)> task;
		std::any arg;
	};

	struct IDRBaseThreadInitParam 
	{
		std::string threadName;
	};

	class IDRBaseThread
	{
	public:
		IDRBaseThread(IDRBaseThreadInitParam* param) {
			m_thredName = param->threadName;
		};
		virtual ~IDRBaseThread() {};

		virtual void initThreadContext() = 0;

		virtual void block() {
			this->initThreadContext();

			std::unique_lock<std::mutex> lck(m_threadMtx);
			while (!m_bStop) {
				m_cv.wait(lck);

				while (m_taskQueue.size()) {
					m_taskMtx.lock();
					auto drTask = m_taskQueue.front();
					m_taskQueue.pop();
					m_taskMtx.unlock();
					drTask.task(drTask.arg);
				}
			}
		}

		virtual void start() = 0;

		virtual void runAsync(std::any arg, std::function<void(std::any)> task) {
			if (m_bStop) {
				return;
			}
			std::lock_guard<std::mutex> lk(m_taskMtx);
			m_taskQueue.emplace(DRThreadTask{task, arg});

			m_cv.notify_one();
		}

		virtual void runSync(std::any arg, std::function<void(std::any)> task) {

		}

		virtual void stop() = 0;

	protected:
		
		std::queue<DRThreadTask> m_taskQueue;
		std::mutex m_taskMtx;
		std::condition_variable m_cv;
		std::mutex m_threadMtx;
		std::mutex m_syncMtx;
		std::atomic_bool m_bStop{ false };
		std::string m_thredName;
	};
}

#endif	//DRSDK_BASE_THREAD
