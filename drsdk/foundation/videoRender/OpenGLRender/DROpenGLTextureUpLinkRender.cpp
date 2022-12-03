#include "DROpenGLTextureUpLinkRender.h"
#include "DROpenGLVideoFrame.h"
#include "DROpenGLHelper.h"
#include "DROpenGLShaderFactory.h"
#include "glad/glad.h"
#include <chrono>
#include <thread>

using namespace drsdk;

static GLfloat ver[] = {
	-1.0f,-1.0f,
	1.0f,-1.0f,
	-1.0f, 1.0f,
	1.0f,1.0f
};

//材质
//static GLfloat tex[] = {
//	0.0f, 1.0f,
//	1.0f, 1.0f,
//	0.0f, 0.0f,
//	1.0f, 0.0f
//};

float vertices[] = {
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

DROpenGLTextureUpLinkRender::DROpenGLTextureUpLinkRender() : IDRBaseVideoRender()
{
}

DROpenGLTextureUpLinkRender::~DROpenGLTextureUpLinkRender()
{
	glDeleteBuffers(1, &m_VBO);
	glDeleteBuffers(1, &m_VAO);
}

DRResult DROpenGLTextureUpLinkRender::init()
{
	//后续计划，添加shander type，根据不同的输入进行load shader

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


	//auto attrVex = m_shader.GetAttributeLocation("vertexIn");
	//glVertexAttribPointer(attrVex, 2, GL_FLOAT, GL_FALSE, 0, ver);
	//glEnableVertexAttribArray(attrVex);

	//auto attrTex = m_shader.GetAttributeLocation("textureIn");
	//glVertexAttribPointer(attrTex, 2, GL_FLOAT, GL_FALSE, 0, tex);
	//glEnableVertexAttribArray(attrTex);

	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::renderTexture(const std::shared_ptr<IDRVideoFrame>& frame,
													 const std::shared_ptr<IDRVideoFrame>& texture, 
													 const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	//unsigned int framebuffer;
	//glGenFramebuffers(1, &framebuffer);
	//glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);
	//// create a color attachment texture
	//unsigned int textureColorbuffer;
	//glGenTextures(1, &textureColorbuffer);
	//glBindTexture(GL_TEXTURE_2D, textureColorbuffer);
	//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1920, 1080, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	//glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, textureColorbuffer, 0);
	//// create a renderbuffer object for depth and stencil attachment (we won't be sampling these)
	//unsigned int rbo;
	//glGenRenderbuffers(1, &rbo);
	//glBindRenderbuffer(GL_RENDERBUFFER, rbo);
	//glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, 1920, 1080); // use a single renderbuffer object for both a depth AND stencil buffer.
	//glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, rbo); // now actually attach it
	//																							  // now that we actually created the framebuffer and added all attachments we want to check if it is actually complete now
	//glBindFramebuffer(GL_FRAMEBUFFER, 0);

	//if (!m_shader.isReady()) {
	//	return DRR_FAIL;
	//}

	//glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

	auto fmt = frame->getPixelFormat();

	switch (fmt)
	{
	case drsdk::DRPIXFMT_NONE:
		break;
	case drsdk::DRPIXFMT_RED:
		break;
	case drsdk::DRPIXFMT_YUV420P:
		uplinkYuv420Frame(frame, texture, glAllocater);
		break;

	case drsdk::DRPIXFMT_NV12:
		uplinkNV12Frame(frame, texture, glAllocater);
		break;
	case drsdk::DRPIXFMT_NV21:
		break;
	case drsdk::DRPIXFMT_RGB:
		break;
	case drsdk::DRPIXFMT_RGBA:
		break;
	case drsdk::DRPIXFMT_BGRA:
		break;
	case drsdk::DRPIXFMT_YUV422P10LE:
		uplinkYuv422P10Frame(frame, texture, glAllocater);
		break;
	default:
		break;
	}

	

	//glBindFramebuffer(GL_FRAMEBUFFER, 0);

	//DRDumpOpenGLTexture(textureColorbuffer, DRSizei{1920, 1080}, DRPIXFMT_RGBA, "./dump.png");


	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::renderTextureEx(const std::shared_ptr<IDRVideoFrame>& frame, std::shared_ptr<IDRVideoFrame> texture, const std::shared_ptr<DRGraphContext>& context)
{
	context->getGLContext()->getDefaultFrameBuffer()->bindFrameBuffer();

	auto glTexture = std::dynamic_pointer_cast<DROpenGLVideoFrame>(texture);
	context->getGLContext()->getDefaultFrameBuffer()->bindTexture(glTexture->getTextureId());

	renderTexture(frame, texture, context->getVideoFrameAllocater(true));

	context->getGLContext()->getDefaultFrameBuffer()->unbindFrameBuffer();

	return DRResult();
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkYuv420Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	std::shared_ptr<DROpenGLShader> shader;
	GLShaderContext ctx;
	ctx.pixfmt = DRPIXFMT_YUV420P;
	ctx.nDepthBit = 8;
	ctx.frmColSpace = COLORSPACE_REC_709;
	ctx.canvasColSpace = COLORSPACE_REC_709;
	ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
	DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
	shader->use();
	init();

	auto size = frame->getFrameSize();
	DRImageBuffer buffer;
	frame->getImageBuffer(buffer);
	std::shared_ptr<DROpenGLVideoFrame> tex_y = nullptr, tex_u = nullptr, tex_v = nullptr;
	tex_y = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size, buffer.data[0]));
	tex_u = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[1]));
	tex_v = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[2]));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex_y->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth, size.nHeight, GL_RED, GL_UNSIGNED_BYTE, buffer.data[0]);
	shader->setInt("tex_y", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_u->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[1]);
	shader->setInt("tex_u", 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, tex_v->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[2]);
	shader->setInt("tex_v", 2);

	//m_shader.use();
	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkYuv420P10LEFrame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	std::shared_ptr<DROpenGLShader> shader;
	GLShaderContext ctx;
	ctx.pixfmt = DRPIXFMT_YUV420P10LE;
	ctx.nDepthBit = 10;
	ctx.frmColSpace = COLORSPACE_REC_2020;
	ctx.canvasColSpace = COLORSPACE_REC_2020;
	ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
	DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
	shader->use();
	init();

	auto size = frame->getFrameSize();
	DRImageBuffer buffer;
	frame->getImageBuffer(buffer);
	std::shared_ptr<DROpenGLVideoFrame> tex_y = nullptr, tex_u = nullptr, tex_v = nullptr;
	tex_y = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size, buffer.data[0]));
	tex_u = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[1]));
	tex_v = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[2]));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex_y->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth, size.nHeight, GL_RED, GL_UNSIGNED_BYTE, buffer.data[0]);
	shader->setInt("tex_y", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_u->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[1]);
	shader->setInt("tex_u", 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, tex_v->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[2]);
	shader->setInt("tex_v", 2);

	//m_shader.use();
	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkNV12Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	std::shared_ptr<DROpenGLShader> shader;
	GLShaderContext ctx;
	ctx.pixfmt = DRPIXFMT_NV12;
	ctx.nDepthBit = 8;
	ctx.frmColSpace = COLORSPACE_REC_709;
	ctx.canvasColSpace = COLORSPACE_REC_709;
	ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
	DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
	shader->use();
	init();

	auto size = frame->getFrameSize();
	DRImageBuffer buffer;
	frame->getImageBuffer(buffer);
	std::shared_ptr<DROpenGLVideoFrame> tex_y = nullptr, tex_uv = nullptr;
	tex_y = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size, buffer.data[0]));
	tex_uv = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED_ALPHA, {size.nWidth / 2, size.nHeight / 2}, buffer.data[1]));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex_y->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth, size.nHeight, GL_LUMINANCE, GL_UNSIGNED_BYTE, buffer.data[0]);
	shader->setInt("tex_y", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_uv->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_LUMINANCE_ALPHA, GL_UNSIGNED_BYTE, buffer.data[1]);
	shader->setInt("tex_uv", 1);

	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkYuv422Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	return DRResult();
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkYuv422P10Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	std::shared_ptr<DROpenGLShader> shader;
	GLShaderContext ctx;
	ctx.pixfmt = DRPIXFMT_YUV422P10LE;
	ctx.nDepthBit = 10;
	ctx.frmColSpace = COLORSPACE_REC_709;
	ctx.canvasColSpace = COLORSPACE_REC_709;
	ctx.frmColRange = DRCOL_RANGE_UNSPECIFIED;
	DROpenGLShaderFactory::getOpenGLShader(ctx, shader);
	shader->use();
	init();

	auto size = frame->getFrameSize();
	DRImageBuffer buffer;
	frame->getImageBuffer(buffer);
	std::shared_ptr<DROpenGLVideoFrame> tex_y = nullptr, tex_u = nullptr, tex_v = nullptr;
	tex_y = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED16, size, buffer.data[0]));
	tex_u = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED16, DRSizei(size.nWidth / 2, size.nHeight), buffer.data[1]));
	tex_v = std::dynamic_pointer_cast<DROpenGLVideoFrame>(glAllocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED16, DRSizei(size.nWidth / 2, size.nHeight), buffer.data[2]));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex_y->getTextureId());
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R16, size.nWidth, size.nHeight, 0, GL_RED, GL_UNSIGNED_SHORT, buffer.data[0]);
	shader->setInt("tex_y", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_u->getTextureId());
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R16, size.nWidth / 2, size.nHeight, 0, GL_RED, GL_UNSIGNED_SHORT, buffer.data[1]);
	shader->setInt("tex_u", 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, tex_v->getTextureId());
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R16, size.nWidth / 2, size.nHeight, 0, GL_RED, GL_UNSIGNED_SHORT, buffer.data[2]);
	shader->setInt("tex_v", 2);

	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	return DRR_OK;
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkYuv444Frame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	return DRResult();
}

DRResult drsdk::DROpenGLTextureUpLinkRender::uplinkRgbFrame(const std::shared_ptr<IDRVideoFrame>& frame, const std::shared_ptr<IDRVideoFrame>& texture, const std::shared_ptr<IDRBaseAllocater>& glAllocater)
{
	return DRResult();
}
