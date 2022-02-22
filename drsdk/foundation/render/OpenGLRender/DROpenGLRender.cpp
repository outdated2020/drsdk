#include "DROpenGLRender.h"

using namespace drsdk;

DROpenGLRender::DROpenGLRender()
{
}

DROpenGLRender::~DROpenGLRender()
{
}

DRResult DROpenGLRender::init()
{
	return DRR_OK;
}

DRResult DROpenGLRender::setBackGroupColor(DRColor<uint8_t> rgba)
{
	m_bgColor = rgba;
	return DRR_OK;
}

DRResult DROpenGLRender::loadProgram(const std::string& vertexShader, const std::string& fragmentShader)
{
	return DRR_OK;
}

DRResult DROpenGLRender::renderTexutre(std::shared_ptr<IDRVideoFrame> frame)
{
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
