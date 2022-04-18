#include "DROpenGLVideoFrame.h"

using namespace drsdk;

DROpenGLVideoFrame::DROpenGLVideoFrame(const DROpenGLVideoFrameParam* param) : IDRVideoFrame(param), m_textureId(param->texId)
{
}

DROpenGLVideoFrame::~DROpenGLVideoFrame()
{
	m_pAllocator->deallocVideoFrameBuffer(this);
}

DRResult DROpenGLVideoFrame::getImageBuffer(DRImageBuffer& buf)
{
	return DRR_OK;
}

int64_t DROpenGLVideoFrame::getDecodeTime()
{
	return DRR_OK;
}

int64_t DROpenGLVideoFrame::getPresentTime()
{
	return DRR_OK;
}

DRPixelFormat DROpenGLVideoFrame::getPixelFormat() const
{
	return m_pixFmt;
}

DRResult DROpenGLVideoFrame::downLinkToMemory(std::shared_ptr<IDRVideoFrame>& pFrame)
{
	return DRR_OK;
}

DRResult drsdk::DROpenGLVideoFrame::uploadHostMemoryToTexture(uint8_t* data)
{
	return DRR_OK;
}
