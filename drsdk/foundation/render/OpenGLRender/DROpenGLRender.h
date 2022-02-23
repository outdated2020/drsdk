#ifndef DRSDK_OPENGL_RENDER_H
#define DRSDK_OPENGL_RENDER_H

#include "DRBaseRender.h"
#include "glad/glad.h"

namespace drsdk
{
	class DROpenGLRender : public IDRBaseRender
	{
		DROpenGLRender();
		virtual ~DROpenGLRender();


	public:
		virtual DRResult init() override;


		virtual DRResult setBackGroupColor(DRColor<uint8_t> rgba) override;


		virtual DRResult renderTexutre(std::shared_ptr<IDRVideoFrame> frame) override;


		virtual DRResult renderBackGroupColor() override;


		virtual DRResult resize(int nWidth, int nHeight) override;

	private:
		virtual DRResult loadProgram(const std::string& vertexShader, const std::string& fragmentShader);

	private:
		DRSizei m_winSize;
	};
}

#endif //DRSDK_OPENGL_RENDER_H
