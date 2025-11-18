#ifndef DRSDK_OPENGL_CONTEXT_H
#define DRSDK_OPENGL_CONTEXT_H

#include "IDRRenderContext.h"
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

	class DROpenGLContext : public IDRRenderContext
	{
	public:
		DROpenGLContext(void* hWnd);

		virtual ~DROpenGLContext();

		bool init() override;

		void uninit() override;

		bool makeCurrentContext() override;

		void stop() override;

		void setSwapIntervalEXT(bool bOpen = false) override;

		void swapBuffer() override;

		void resize() override;

		void flush() override;

		void finish() override;

		void clearColor() override;

		std::shared_ptr<DROpenGLFrameBuffer> getDefaultFrameBuffer();

		

	private:
		bool createRenderContext();

		bool loadGLInterface();
#ifdef WIN32
		void createGLContextWinImpl();

		void destoryGLContextWinImpl();
#endif //WIN32

	private:
		std::shared_ptr<DROpenGLFrameBuffer> m_defaultFbo;

#ifdef WIN32
		HGLRC m_hGLRC = nullptr;
		HDC m_hDC = nullptr;
#endif //  WIN32

	};
}

#endif //DRSDK_OPENGL_CONTEXT_H