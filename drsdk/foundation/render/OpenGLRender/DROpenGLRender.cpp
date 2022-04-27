#include "DROpenGLRender.h"
#include "DROpenGLVideoFrame.h"
#include <chrono>
#include <thread>

using namespace drsdk;

#define GL_VERTEX_INDEX 4
#define GL_TEXTURE_INDEX 5

static GLfloat ver[] = {
	-1.0f,-1.0f,
	1.0f,-1.0f,
	-1.0f, 1.0f,
	1.0f,1.0f
};

//材质
static GLfloat tex[] = {
	0.0f, 1.0f,
	1.0f, 1.0f,
	0.0f, 0.0f,
	1.0f, 0.0f
};

float vertices[] = {
	// positions    // texture coords
	 -1.0f, -1.0f,   0.0f, 1.0f, // top right
	 1.0f, -1.0f,   1.0f, 1.0f, // bottom right
	-1.0f, 1.0f,   0.0f, 0.0f, // bottom left
	1.0f,  1.0f,   1.0f, 0.0f  // top left 
};

DROpenGLRender::DROpenGLRender(std::shared_ptr<IDRBaseAllocater> allocater) : IDRBaseRender(allocater)
{
}

DROpenGLRender::~DROpenGLRender()
{
	glDeleteBuffers(1, &m_VBO);
	glDeleteBuffers(1, &m_VAO);
}

DRResult DROpenGLRender::init(const char* pVertexShader, const char* pFragmetnShader)
{
	//后续计划，添加shander type，根据不同的输入进行load shader；
	//实现ShaderFactory
	m_shader.init(pVertexShader, pFragmetnShader);

	glGenVertexArrays(1, &m_VAO);
	glGenBuffers(1, &m_VBO);

	glBindVertexArray(m_VAO);

	glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
;
	// position attribute
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// texture coord attribute
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	return DRR_OK;
}

DRResult DROpenGLRender::setBackGroupColor(DRColor<uint8_t> rgba)
{
	m_bgColor = rgba;
	return DRR_OK;
}

DRResult DROpenGLRender::loadProgram(const char* vertexShader, const char* fragmentShader)
{
	m_shader.init(vertexShader, fragmentShader);

	return DRR_OK;
}

DRResult DROpenGLRender::renderTexutre(const std::shared_ptr<IDRVideoFrame>& frame, std::shared_ptr<IDRVideoFrame>& texture)
{
	if (!m_shader.isReady()) {
		return DRR_FAIL;
	}

	auto size = frame->getFrameSize();
	DRImageBuffer buffer;
	frame->getImageBuffer(buffer);
	std::shared_ptr<DROpenGLVideoFrame> tex_y = nullptr, tex_u = nullptr, tex_v = nullptr;
	tex_y = std::dynamic_pointer_cast<DROpenGLVideoFrame>(m_allocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size, buffer.data[0]));
	tex_u = std::dynamic_pointer_cast<DROpenGLVideoFrame>(m_allocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[1]));
	tex_v = std::dynamic_pointer_cast<DROpenGLVideoFrame>(m_allocater->allocVideoFrameBuffer(DRPixelFormat::DRPIXFMT_RED, size / 2, buffer.data[2]));
	
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, tex_y->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth, size.nHeight, GL_RED, GL_UNSIGNED_BYTE, buffer.data[0]);
	m_shader.setInt("tex_y", 0);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, tex_u->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[1]);
	m_shader.setInt("tex_u", 1);
	
	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, tex_v->getTextureId());
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.nWidth / 2, size.nHeight / 2, GL_RED, GL_UNSIGNED_BYTE, buffer.data[2]);
	m_shader.setInt("tex_v", 2);

	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	m_shader.use();
	glBindVertexArray(m_VAO);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	glFlush();

	//std::this_thread::sleep_for(std::chrono::microseconds(10));

	return DRR_OK;
}

DRResult DROpenGLRender::renderBackGroupColor()
{
	return DRR_OK;
}

DRResult DROpenGLRender::resize(int nWidth, int nHeight)
{
	m_winSize.nWidth = nWidth;
	m_winSize.nHeight = nHeight;

	glViewport(0, 0, nWidth, nHeight);
	return DRR_OK;
}
