#ifndef IDR_RENDER_CONTEXT_H
#define IDR_RENDER_CONTEXT_H

#include "DRBasicDef.h"

namespace drsdk {
	class IDRRenderContext {
	public:
		IDRRenderContext(void* hWnd) { m_hWnd = hWnd; };

		~IDRRenderContext() {};

		virtual bool init() = 0;

		virtual void uninit() = 0;

		virtual bool makeCurrentContext() = 0;

		virtual void stop() = 0;

		virtual void setSwapIntervalEXT(bool bOpen = false) = 0;

		virtual void swapBuffer() = 0;

		virtual void resize() = 0;

		virtual void setColor(const DRColor<float>& color) {
			m_bkColor = color;
		}

		virtual DRColor<float> getColor() const {
			return m_bkColor;
		}

		virtual void* getHwnd() const {
			return m_hWnd;
		}

		virtual void flush() = 0;

		virtual void finish() = 0;

		virtual void clearColor() = 0;

	private:
		DRColor<float> m_bkColor = { 0.0f, 0.0f, 0.0f, 0.0f };
		void* m_hWnd = nullptr;
	};
}

#endif //IDR_RENDER_CONTEXT_H
