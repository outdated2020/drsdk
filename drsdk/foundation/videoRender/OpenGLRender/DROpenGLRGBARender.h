#pragma once

#include "DRBaseVideoRender.h"
#include "DROpenGLShader.h"
#include <limits>

namespace drsdk {
	class DROpenGLRGBARender : public IDRBaseVideoRender {
	public:
		DROpenGLRGBARender();
		virtual ~DROpenGLRGBARender();

		virtual DRResult init() override;

		virtual DRResult renderTexture(const std::shared_ptr<IDRVideoFrame>& frame, 
			const std::shared_ptr<IDRVideoFrame>& texture, 
			const std::shared_ptr<IDRBaseAllocater>& glAllocater) override;

		virtual DRResult renderTextureEx(const std::shared_ptr<IDRVideoFrame>& frame,
			std::shared_ptr<IDRVideoFrame> texture,
			const std::shared_ptr<DRGraphContext>& context);

	private:
		unsigned int m_VBO = 0;
		unsigned int m_VAO = 0;

	};
}