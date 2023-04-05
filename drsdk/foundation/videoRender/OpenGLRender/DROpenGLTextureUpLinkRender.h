#ifndef DRSDK_OPENGL_RENDER_H
#define DRSDK_OPENGL_RENDER_H

#include "DRBaseVideoRender.h"
#include "DROpenGLShader.h"


namespace drsdk
{
	class DROpenGLTextureUpLinkRender : public IDRBaseVideoRender
	{
	public:
		DROpenGLTextureUpLinkRender();

		virtual ~DROpenGLTextureUpLinkRender();

		virtual DRResult init() override;

		DRResult renderTexture(const std::shared_ptr<IDRVideoFrame>& frame, 
			const std::shared_ptr<IDRVideoFrame>& texture, 
			const std::shared_ptr<IDRBaseAllocater>& glAllocater) override;

		DRResult renderTextureEx(const std::shared_ptr<IDRVideoFrame>& frame,
			std::shared_ptr<IDRVideoFrame> texture,
			const std::shared_ptr<DRGraphContext>& context) override;

	private:
		DRResult uplinkYuv420Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkYuv420P10LEFrame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkNV12Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkYuv422Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkYuv422P10Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkYuv444Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

		DRResult uplinkRgbFrame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater);

	private:
		//DROpenGLShader m_shader;
		unsigned int m_VBO = 0, m_VAO = 0;
		DRVertexData m_vertexData;
	};
}

#endif //DRSDK_OPENGL_RENDER_H
