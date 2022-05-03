#ifndef DRSDK_OPENGL_RENDER_H
#define DRSDK_OPENGL_RENDER_H

#include "DRBaseVideoRender.h"
#include "DROpenGLShader.h"
#include "glad/glad.h"

namespace drsdk
{
	class DROpenGLRender : public IDRBaseVideoRender
	{
	public:
		DROpenGLRender(std::shared_ptr<IDRBaseAllocater> allocater);

		virtual ~DROpenGLRender();

		virtual DRResult init(const char* pVertexShader, const char* pFragmetnShader) override;

		virtual DRResult setBackGroupColor(DRColor<uint8_t> rgba) override;

		virtual DRResult renderTexutre(const std::shared_ptr<IDRVideoFrame>& frame, std::shared_ptr<IDRVideoFrame>& texture) override;

		virtual DRResult renderBackGroupColor() override;

		virtual DRResult resize(int nWidth, int nHeight) override;

	private:
		virtual DRResult loadProgram(const char* vertexShader, const char* fragmentShader);

	private:
		DRSizei m_winSize;
		DROpenGLShader m_shader;
		unsigned int m_VBO = 0, m_VAO = 0;
	};
}

#endif //DRSDK_OPENGL_RENDER_H
