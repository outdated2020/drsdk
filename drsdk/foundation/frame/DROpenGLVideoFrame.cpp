#include "DROpenGLVideoFrame.h"

using namespace drsdk;

DROpenGLVideoFrame::DROpenGLVideoFrame()
{
}

DROpenGLVideoFrame::~DROpenGLVideoFrame()
{
}

DRResult DROpenGLVideoFrame::getImageBuffer(DRImageBuffer& buf)
{
	throw std::logic_error("The method or operation is not implemented.");
}

int64_t DROpenGLVideoFrame::getDecodeTime()
{
	throw std::logic_error("The method or operation is not implemented.");
}

int64_t DROpenGLVideoFrame::getPresentTime()
{
	throw std::logic_error("The method or operation is not implemented.");
}

DRPixelFormat DROpenGLVideoFrame::getPixelFormat() const
{
	throw std::logic_error("The method or operation is not implemented.");
}

DRResult DROpenGLVideoFrame::downLinkToMemory(std::shared_ptr<IDRVideoFrame>& pFrame)
{
	throw std::logic_error("The method or operation is not implemented.");
}