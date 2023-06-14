#ifndef DRSDK_BASE_THREAD
#define DRSDK_BASE_THREAD

#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <any>
#include <string>
#include "tracy/Tracy.hpp"

namespace drsdk
{
	enum class TaskPriority {
		TaskPriority_Normal	= 0,
		TaskPriority_High	= 1,
	};

	struct DRThreadTask
	{
		std::function<void(std::any)> task;
		std::any arg;
		TaskPriority priority = TaskPriority::TaskPriority_Normal;
		friend bool operator< (DRThreadTask const& ta, DRThreadTask const& tb) {
			return ta.priority < tb.priority;
		}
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

				while (!m_taskQueue.empty()) {
					m_taskMtx.lock();
					auto drTask = m_taskQueue.top();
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

			if (m_bStop) {	//double check
				return;
			}

			m_taskQueue.emplace(DRThreadTask{task, arg});

			m_cv.notify_one();
		}

		virtual void runSync(std::any arg, std::function<void(std::any)> task) {
			auto block = [&](std::any) {
				task(arg);
				m_bFinishSyncTask = true;
				m_syncCv.notify_one();
			};

			m_bFinishSyncTask = false;

			m_taskMtx.lock();

			std::unique_lock<decltype(m_syncMtx)> lk(m_syncMtx);
			m_taskQueue.push(DRThreadTask{ block, nullptr, TaskPriority::TaskPriority_High });

			m_cv.notify_one();

			m_taskMtx.unlock();

			m_syncCv.wait(lk, [&]() {
				return m_bFinishSyncTask.load();
				});
		}

		virtual void clear() {
			auto block = [&](std::any) {
				std::lock_guard<decltype(m_taskMtx)> locker(m_taskMtx);
				while (!m_taskQueue.empty()) {
					m_taskQueue.pop();
				}
			};

			this->runSync(nullptr, block);

		}

		virtual void stop() = 0;

	protected:
		
		std::priority_queue<DRThreadTask> m_taskQueue;
		std::mutex m_taskMtx;
		std::condition_variable m_cv;
		std::mutex m_threadMtx;
		std::mutex m_syncMtx;
		std::atomic_bool m_bStop{ false };
		std::atomic_bool m_bFinishSyncTask{ false };
		std::string m_thredName;
		std::condition_variable m_syncCv;
	};
}

#endif	//DRSDK_BASE_THREAD
