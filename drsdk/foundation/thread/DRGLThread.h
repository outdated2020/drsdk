#ifndef DRSDK_GL_THREAD_H
#define DRSDK_GL_THREAD_H

#include <chrono>
#include "DRGLThread.h"
#include "DROpenGLContext.h"
#ifdef WIN32
#include <Windows.h>
#include <wingdi.h>

#pragma comment(lib, "opengl32.lib")
#endif // WIN32

using namespace std::chrono_literals;

namespace drsdk
{
	struct DRGLThreadInitParam : public IDRBaseThreadInitParam
	{
		void* hWnd = nullptr;
		std::shared_ptr<DROpenGLContext> glContext = nullptr;
	};

	class DRGLThread : public IDRBaseThread
	{
	public:
		DRGLThread(IDRBaseThreadInitParam* param) : IDRBaseThread(param){
			auto glThreadParam = static_cast<DRGLThreadInitParam*>(param);
			m_glContext = glThreadParam->glContext;
		};
		~DRGLThread() {
#ifdef WIN32
			m_glContext->stop();
#endif // WIN32
			stop();
		};

		virtual void initThreadContext() {
			m_glContext->createGLContext();
			m_glContext->makeCurrentGLContext();
			m_glContext->loadGLInterface();
			m_glContext->setSwapIntervalEXT(false);
			m_glContext->resize();
			m_glContext->setColor(DRColor<float>(0.5F, 0.5F, 0.5F, 1.0F));
			m_glContext->clearColor();
			m_glContext->flush();
			m_glContext->swapBuffer();

			m_bInitRenderContext = true;
		};

		virtual void start() override {
			if (!m_thread.joinable()) {
				m_thread = std::thread(&DRGLThread::block, this);
#if WIN32
				SetThreadPriority(m_thread.native_handle(), THREAD_PRIORITY_TIME_CRITICAL);
				//pthread_setschedparam
#endif
			}

			while (!m_bInitRenderContext) {
				std::this_thread::sleep_for(10ms);
			}
		}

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
					//m_glContext->swapBuffer();
				}
			}
		}

		virtual void stop() override {
			m_bStop = true;
			m_cv.notify_all();

			if (m_thread.joinable()) {
				m_thread.join();
			}
		}

	private:
		std::thread m_thread;
		std::atomic_bool m_bInitRenderContext = { false };
		std::shared_ptr<DROpenGLContext> m_glContext = nullptr;
	};
}

#endif //DRSDK_GL_THREAD_H
