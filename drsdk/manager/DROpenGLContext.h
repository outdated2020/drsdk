#ifndef DRSDK_OPENGL_CONTEXT_H
#define DRSDK_OPENGL_CONTEXT_H

#include "DRBasicDef.h"
#include "glad/glad.h"
#include <vector>
#include <memory>

#ifdef WIN32
#include <Windows.h>
#include <wingdi.h>
#endif //WIN32

namespace drsdk
{
	class DROpenGLFrameBuffer {
	public:
		DROpenGLFrameBuffer();
		~DROpenGLFrameBuffer();
		void bindFrameBuffer();
		void unbindFrameBuffer();
		void bindTexture(unsigned int texture, int x, int y, int w, int h);
		void unbindTexture();

	private:
		unsigned int m_fbo = 0;
	};

	class DROpenGLContext
	{
	public:
		DROpenGLContext(void* hWnd);

		~DROpenGLContext();

		bool createGLContext();

		bool loadGLInterface();

		bool makeCurrentGLContext();

		void stop();

		void setSwapIntervalEXT(bool bOpen = false);

		void swapBuffer();

		void resize();

		void setColor(const DRColor<float>& color);

		void flush();

		void finish();

		void clearColor();

		std::shared_ptr<DROpenGLFrameBuffer> getDefaultFrameBuffer();

	private:
#ifdef WIN32
		void createGLContextWinImpl();
#endif //WIN32

	private:
		void* m_hWnd = nullptr;
		std::shared_ptr<DROpenGLFrameBuffer> m_defaultFbo;
		DRColor<float> m_bkColor = { 0.0f, 0.0f, 0.0f, 0.0f};

#ifdef WIN32
		HGLRC m_hGLRC = nullptr;
		HDC m_hDC = nullptr;
#endif //  WIN32

	};
}

#endif //DRSDK_OPENGL_CONTEXT_H