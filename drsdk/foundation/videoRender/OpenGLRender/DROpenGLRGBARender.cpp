#include "DROpenGLRGBARender.h"
#include "DROpenGLShaderFactory.h"
#include "DROpenGLVideoFrame.h"

//²ÄÖÊ
//static GLfloat tex[] = {
//	0.0f, 1.0f,
//	1.0f, 1.0f,
//	0.0f, 0.0f,
//	1.0f, 0.0f
//};

static float vertices[] = {
	// positions    // texture coords
	 -1.0f, -1.0f,   0.0f, 1.0f, // top right
	 1.0f, -1.0f,   1.0f, 1.0f, // bottom right
	-1.0f, 1.0f,   0.0f, 0.0f, // bottom left
	1.0f,  1.0f,   1.0f, 0.0f  // top left 
	// - 0.5f, -0.5f,   0.0f, 1.0f, // top right
	// 0.5f, -0.5f,   1.0f, 1.0f, // bottom right
	//-0.5f, 0.5f,   0.0f, 0.0f, // bottom left
	//0.5f,  0.5f,   1.0f, 0.0f  // top left 
};

namespace drsdk {
	DROpenGLRGBARender::DROpenGLRGBARender()
	{
	}

	DROpenGLRGBARender::~DROpenGLRGBARender()
	{
		if (m_VBO) {
			glDeleteBuffers(1, &m_VBO);
			m_VBO = 0;
		}

		if (m_VAO) {
			glDeleteBuffers(1, &m_VAO);
			m_VAO = 0;
		}
	}

	DRResult DROpenGLRGBARender::init()
	{
		if (!m_VAO && !m_VBO) {
			glGenVertexArrays(1, &m_VAO);
			glGenBuffers(1, &m_VBO);

			glBindVertexArray(m_VAO);

			glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
			glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

			// position attribute
			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
			glEnableVertexAttribArray(0);

			// texture coord attribute
			glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
			glEnableVertexAttribArray(1);
		}
		return DRR_OK;
	}

	DRResult DROpenGLRGBARender::renderTexture(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
	{
		//glViewport(0, 0, 1920, 1080);

		std::shared_ptr<DROpenGLShader> shader;
		GLShaderContext ctx;
		ctx.pixfmt = DRPIXFMT_RGBA;
		ctx.nDepthBit = 8;
		ctx.frmColSpace = COLORSPACE_REC_709;
		ctx.canvasColSpace = COLORSPACE_REC_709;
		ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
		DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
		shader->use();

		init();

		std::shared_ptr<DROpenGLVideoFrame> glTex = std::dynamic_pointer_cast<DROpenGLVideoFrame>(frame);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, glTex->getTextureId());
		
		glBindVertexArray(m_VAO);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		

		return DRR_OK;
	}

	DRResult DROpenGLRGBARender::renderTextureEx(const std::shared_ptr<IDRVideoFrame>& frame, std::shared_ptr<IDRVideoFrame> texture, const std::shared_ptr<DRGraphContext>& context)
	{
		std::shared_ptr<DROpenGLShader> shader;
		GLShaderContext ctx;
		ctx.pixfmt = DRPIXFMT_RGBA;
		ctx.nDepthBit = 8;
		ctx.frmColSpace = COLORSPACE_REC_709;
		ctx.canvasColSpace = COLORSPACE_REC_709;
		ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
		DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
		shader->use();

		init();

		context->getGLContext()->getDefaultFrameBuffer()->bindFrameBuffer();

		auto glTexture = std::dynamic_pointer_cast<DROpenGLVideoFrame>(texture);
		context->getGLContext()->getDefaultFrameBuffer()->bindTexture(glTexture->getTextureId(), 0, 0, 1920, 1080);

		auto size = frame->getFrameSize();
		std::shared_ptr<DROpenGLVideoFrame> tex = std::dynamic_pointer_cast<DROpenGLVideoFrame>(context->getVideoFrameAllocater()->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_BGRA, size, nullptr));

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, tex->getTextureId());

		glBindVertexArray(m_VAO);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		context->getGLContext()->getDefaultFrameBuffer()->unbindFrameBuffer();

		return DRR_OK;
	}

}