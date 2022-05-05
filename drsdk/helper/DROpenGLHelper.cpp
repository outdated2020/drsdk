#include "DROpenGLHelper.h"
#include "DRPngHelper.h"
#include "glad/glad.h"
#include <vector>

namespace drsdk
{
	bool DRDumpOpenGLTexture(unsigned int texId, DRSizei size, DRPixelFormat fmt, const std::string& path)
	{
		if (texId <= 0) {
			return false;
		}

		int bytePerPixel = 0;
		GLenum pixelType = GL_RGBA;
		switch (fmt)
		{
		case drsdk::DRPIXFMT_NONE:
			break;
		case drsdk::DRPIXFMT_RED:
			pixelType = GL_RED;
			bytePerPixel = 1;
			break;
		case drsdk::DRPIXFMT_YUV420P:
			break;
		case drsdk::DRPIXFMT_NV12:
			break;
		case drsdk::DRPIXFMT_NV21:
			break;
		case drsdk::DRPIXFMT_RGB:
			pixelType = GL_RGB;
			bytePerPixel = 3;
			break;
		case drsdk::DRPIXFMT_RGBA:
			pixelType = GL_RGBA;
			bytePerPixel = 4;
			break;
		case drsdk::DRPIXFMT_BGRA:
			pixelType = GL_BGRA;
			bytePerPixel = 4;
			break;
		default:
			break;
		}

		bool bSuccess = false;
		int length = size.getArea() * bytePerPixel;
		std::vector<uint8_t> buffer(length);
		if (buffer.data()) {
			glBindTexture(GL_TEXTURE_2D, texId);
			glReadPixels(0, 0, size.nWidth, size.nHeight, pixelType, GL_UNSIGNED_BYTE, buffer.data());
			glBindTexture(GL_TEXTURE_2D, 0);

			bSuccess = DRWritePng(size, fmt, buffer.data(), path);

			delete buffer;
		}

		

		return bSuccess;
	}
}