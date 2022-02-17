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
	struct DRBaseThreadInitParam 
	{

	};

	class IDRBaseThread
	{
	public:
		IDRBaseThread(DRBaseThreadInitParam* param) {};
		virtual ~IDRBaseThread() { stop(); };

		virtual void init() {  };

		virtual void block() {
			this->init();

			std::unique_lock<std::mutex> lck(m_taskMtx);
			while (!m_bStop) {
				m_cv.wait(lck);

				while (m_highPriorityQueue.size()) {
					m_highQueueMtx.lock();
					auto task = m_highPriorityQueue.front();
					m_highPriorityQueue.pop();
					m_highQueueMtx.unlock();

					task();
				}

				while (m_lowPriorityQueue.size()) {
					m_lowQueueMtx.lock();
					auto task = m_lowPriorityQueue.front();
					m_lowPriorityQueue.pop();
					m_lowQueueMtx.unlock();

					task();
				}
			}
		}

		virtual void start() {
			m_thread = std::thread(&IDRBaseThread::block, this);
		}

		virtual void runAsync(std::function<void()> task, bool bHighProtity = false) {
			if (bHighProtity) {
				std::lock_guard<std::mutex> lk(m_highQueueMtx);
				m_highPriorityQueue.emplace(task);
			}
			else {
				std::lock_guard<std::mutex> lk(m_lowQueueMtx);
				m_lowPriorityQueue.emplace(task);
			}

			m_cv.notify_one();
		}

		virtual void runSync(std::function<void()> task) {

		}

		virtual void stop() {
			m_bStop = true;
			m_cv.notify_all();

			if (m_thread.joinable()) {
				m_thread.join();
			}
		}

	private:
		std::thread m_thread;
		std::queue<std::function<void()>> m_lowPriorityQueue;
		std::queue<std::function<void()>> m_highPriorityQueue;
		std::mutex m_lowQueueMtx;
		std::mutex m_highQueueMtx;
		std::condition_variable m_cv;
		std::mutex m_taskMtx;
		std::atomic_bool m_bStop{ false };
	};
}

#endif	//DRSDK_BASE_THREAD
