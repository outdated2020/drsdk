#include "DROpenGLContext.h"

#ifdef WIN32
#include "glad/glad_wgl.h"
#include <assert.h>
#pragma comment(lib, "opengl32.lib")
#endif //WIN32

namespace drsdk
{
	DROpenGLContext::DROpenGLContext(void* hWnd)
		:IDRRenderContext(hWnd)
	{
	}

	DROpenGLContext::~DROpenGLContext()
	{
	}

	bool DROpenGLContext::init()
	{
		createRenderContext();
		makeCurrentContext();
		loadGLInterface();

		return true;
	}

	void DROpenGLContext::uninit()
	{
#ifdef WIN32
		destoryGLContextWinImpl();
#endif
	}

	bool DROpenGLContext::createRenderContext()
	{
		
#ifdef WIN32
		createGLContextWinImpl();
#endif
		loadGLInterface();

		return false;
	}

	bool DROpenGLContext::loadGLInterface()
	{
		gladLoadGL();
#ifdef WIN32
		gladLoadWGL(::GetDC(static_cast<HWND>(getHwnd())));
#endif
		return true;
	}

	bool DROpenGLContext::makeCurrentContext()
	{
#ifdef WIN32
		return wglMakeCurrent(::GetDC(static_cast<HWND>(getHwnd())), m_hGLRC);
#endif
	}

	void DROpenGLContext::stop()
	{
#ifdef WIN32
		if (m_hGLRC) {
			wglDeleteContext(m_hGLRC);
		}
#endif //WIN32
	}

	void DROpenGLContext::setSwapIntervalEXT(bool bOpen)
	{
#ifdef WIN32
		wglSwapIntervalEXT(bOpen);
#endif //WIN32
	}

	void DROpenGLContext::swapBuffer()
	{
#ifdef WIN32
		SwapBuffers(m_hDC);
#endif //WIN32
	}

	void DROpenGLContext::resize()
	{
		int x = 0, y = 0;
		int w = 0, h = 0;
#ifdef WIN32
		tagRECT Rect;
		GetClientRect(static_cast<HWND>(getHwnd()), &Rect);
		w = Rect.right - Rect.left;
		h = Rect.bottom - Rect.top;
#endif //WIN32
		glViewport(x, y, w, h);
	}

	void DROpenGLContext::flush()
	{
		glFlush();
	}

	void DROpenGLContext::finish()
	{
		glFinish();
	}

	void DROpenGLContext::clearColor()
	{
		auto color = getColor();

		glClearColor(color.R, color.G, color.B, color.A);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
	}

	std::shared_ptr<DROpenGLFrameBuffer> DROpenGLContext::getDefaultFrameBuffer()
	{
		if (!m_defaultFbo) {
			m_defaultFbo = std::make_shared<DROpenGLFrameBuffer>();
		}

		return m_defaultFbo;
	}

#ifdef WIN32
	void DROpenGLContext::createGLContextWinImpl()
	{
		m_hDC = ::GetDC(static_cast<HWND>(getHwnd()));

		PIXELFORMATDESCRIPTOR pixelDesc = { 0 };
		pixelDesc.nSize = sizeof(PIXELFORMATDESCRIPTOR);
		pixelDesc.nVersion = 1;
		pixelDesc.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
		pixelDesc.iPixelType = PFD_TYPE_RGBA;
		pixelDesc.cRedBits = 16;
		pixelDesc.cRedShift = 0;
		pixelDesc.cGreenBits = 16;
		pixelDesc.cGreenShift = 0;
		pixelDesc.cBlueBits = 16;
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
		pixelDesc.cColorBits = 32;
		

		INT Format = ::ChoosePixelFormat(m_hDC, &pixelDesc);
		auto bSuccess = ::SetPixelFormat(m_hDC, Format, &pixelDesc);
		m_hGLRC = wglCreateContext(m_hDC);
	}
	void DROpenGLContext::destoryGLContextWinImpl()
	{
		wglDeleteContext(m_hGLRC);
		m_hGLRC = nullptr;
	}
#endif

	DROpenGLFrameBuffer::DROpenGLFrameBuffer()
	{
		glGenFramebuffers(1, &m_fbo);
	}

	DROpenGLFrameBuffer::~DROpenGLFrameBuffer()
	{
		if (m_fbo) {
			glDeleteFramebuffers(1, &m_fbo);
		}
	}

	void DROpenGLFrameBuffer::bindFrameBuffer()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, m_fbo);
	}

	void DROpenGLFrameBuffer::unbindFrameBuffer()
	{
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void DROpenGLFrameBuffer::bindTexture(unsigned int texture, int x, int y, int w, int h)
	{
		glBindTexture(GL_TEXTURE_2D, texture);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture, 0);
		glViewport(x, y, w, h);
	}

	void DROpenGLFrameBuffer::unbindTexture()
	{
		glBindTexture(GL_TEXTURE_2D, 0);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, 0, 0);
	}
}