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
			stop();
		};

		virtual void initThreadContext() {
			tracy::SetThreadName("GL Render Thread");
			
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

		virtual void stop() override {
			if (m_bStop) {
				return;
			}

			auto block = [&](std::any) {
				std::lock_guard<decltype(m_taskMtx)> locker(m_taskMtx);
				while (!m_taskQueue.empty()) {
					m_taskQueue.pop();
				}
#ifdef WIN32
				m_glContext->stop();
#endif // WIN32
				m_glContext = nullptr;

				m_bStop = true;
			};

			this->runSync(nullptr, block);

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
