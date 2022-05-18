#ifndef DRSDK_GL_THREAD_H
#define DRSDK_GL_THREAD_H

#include <chrono>
#include "DRGLThread.h"
#include "glad/glad.h"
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
		void* hWnd;
	};

	class DRGLThread : public IDRBaseThread
	{
	public:
		DRGLThread(IDRBaseThreadInitParam* param) : IDRBaseThread(param){
			auto glThreadParam = static_cast<DRGLThreadInitParam*>(param);
#ifdef WIN32
			m_hWnd = reinterpret_cast<HWND>(glThreadParam->hWnd);
#endif // WIN32

		};
		~DRGLThread() {
#ifdef WIN32
			if (m_hGLRC) {
				wglDeleteContext(m_hGLRC);
			}
#endif // WIN32
			stop();
		};

		virtual void initThreadContext() {
			makeGLContext();
			gladLoadGL();
#ifdef WIN32
			tagRECT Rect;
			GetClientRect(m_hWnd, &Rect);
			glViewport(0, 0, Rect.right - Rect.left, Rect.bottom - Rect.top);
			glClearColor(0.5F, 0.5F, 0.5F, 1.0F);
			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
			glFlush();
			::SwapBuffers(::GetDC(m_hWnd));
#endif // WIN32
			m_bInitRenderContext = true;
		};

		virtual void start() override {
			if (!m_thread.joinable()) {
				m_thread = std::thread(&DRGLThread::block, this);
			}

			while (!m_bInitRenderContext) {
				std::this_thread::sleep_for(10ms);
			}
		}

		virtual void block() {
			this->initThreadContext();
#ifdef WIN32
			auto hdc = ::GetDC(m_hWnd);
#endif
			std::unique_lock<std::mutex> lck(m_threadMtx);
			while (!m_bStop) {
				m_cv.wait(lck);

				while (m_taskQueue.size()) {
					m_taskMtx.lock();
					auto drTask = m_taskQueue.front();
					m_taskQueue.pop();
					m_taskMtx.unlock();
					drTask.task(drTask.arg);
#ifdef WIN32
					SwapBuffers(hdc);
#endif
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
		bool makeGLContext() {	//公共接口，各平台实现放在这里，统一调用
#ifdef WIN32
			auto hdc = ::GetDC(m_hWnd);

			PIXELFORMATDESCRIPTOR pixelDesc = { 0 };
			pixelDesc.nSize = sizeof(PIXELFORMATDESCRIPTOR);
			pixelDesc.nVersion = 1;
			pixelDesc.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
			pixelDesc.iPixelType = PFD_TYPE_RGBA;
			pixelDesc.cDepthBits = 24;
			pixelDesc.cRedBits = 0;
			pixelDesc.cRedShift = 0;
			pixelDesc.cGreenBits = 0;
			pixelDesc.cGreenShift = 0;
			pixelDesc.cBlueBits = 0;
			pixelDesc.cBlueShift = 0;
			pixelDesc.cAlphaBits = 0;
			pixelDesc.cAlphaShift = 0;
			pixelDesc.cAccumBits = 0;
			pixelDesc.cAccumRedBits = 0;
			pixelDesc.cAccumGreenBits = 0;
			pixelDesc.cAccumBlueBits = 0;
			pixelDesc.cAccumAlphaBits = 0;
			pixelDesc.cDepthBits = 32;
			pixelDesc.cStencilBits = 0;
			pixelDesc.cAuxBuffers = 0;
			pixelDesc.iLayerType = PFD_MAIN_PLANE;
			pixelDesc.bReserved = 0;
			pixelDesc.dwLayerMask = 0;
			pixelDesc.dwVisibleMask = 0;
			pixelDesc.dwDamageMask = 0;

			INT Format = ::ChoosePixelFormat(hdc, &pixelDesc);
			auto bSuccess =  ::SetPixelFormat(hdc, Format, &pixelDesc);
			m_hGLRC = wglCreateContext(hdc);
			if (!wglMakeCurrent(hdc, m_hGLRC)) {
				return false;
			}
#endif // WIN32

			return true;
		};

	private:
#ifdef WIN32
		HWND m_hWnd = nullptr;
		HGLRC m_hGLRC = nullptr;
#endif // WIN32
		std::thread m_thread;
		std::atomic_bool m_bInitRenderContext = { false };
	};
}

#endif //DRSDK_GL_THREAD_H
