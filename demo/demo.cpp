#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <atomic>
#include <condition_variable>
#include <iostream>
#include <chrono>

class IDRBaseThread
{
public:
	IDRBaseThread() {};
	virtual ~IDRBaseThread() {};

	virtual void init() {};

	virtual void block() {
		this->init();

		auto tp = std::chrono::system_clock::now();

		std::cout << "Spend " << std::chrono::duration_cast<std::chrono::microseconds>(tp - m_tp).count() << std::endl;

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
		m_tp = std::chrono::system_clock::now();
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

		m_thread.join();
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

	std::chrono::system_clock::time_point m_tp;
};

class Demo
{
public:
	Demo(IDRBaseThread* t) {
		thread_ = t;
		a = 10;
	};
	~Demo() {};

	void printValue() {
		int b = 0;

		auto block = [this, &b]() {
			std::cout << "class Demo: a = " << a << ", b = " << b << std::endl;
		};

		
		thread_->runAsync(block);
	}
	

private:
	IDRBaseThread* thread_;
	int a;
};

int  main() {
	IDRBaseThread t;
	t.start();

	auto block = []() {
		std::cout << "this is task block" << std::endl;
	};

	

	Demo demo(&t);
	demo.printValue();

	t.runAsync(block);

	std::this_thread::sleep_for(std::chrono::milliseconds(1000));
	t.stop();

	return 0;
}
