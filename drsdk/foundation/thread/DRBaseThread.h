#ifndef DRSDK_BASE_THREAD
#define DRSDK_BASE_THREAD

#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <atomic>
#include <condition_variable>

namespace drsdk
{
	struct IDRBaseThreadInitParam 
	{
		std::string threadName;
	};

	class IDRBaseThread
	{
	public:
		IDRBaseThread(IDRBaseThreadInitParam* param) {
			
		};
		virtual ~IDRBaseThread() {};

		virtual void initThreadContext() = 0;

		virtual void block() = 0;

		virtual void start() = 0;

		virtual void runAsync(std::function<void()> task) {
			std::lock_guard<std::mutex> lk(m_taskMtx);
			m_taskQueue.emplace(task);

			m_cv.notify_one();
		}

		virtual void runSync(std::function<void()> task) {

		}

		virtual void stop() = 0;

	protected:
		
		std::queue<std::function<void()>> m_taskQueue;
		std::mutex m_taskMtx;
		std::condition_variable m_cv;
		std::mutex m_threadMtx;
		std::atomic_bool m_bStop{ false };
		std::string m_thredName;
	};
}

#endif	//DRSDK_BASE_THREAD
