#include "DROpenGLHelper.h"
#include "DRPngHelper.h"
#include "glad/glad.h"

namespace drsdk
{
	bool DRDumpOpenGLTexture(unsigned int texId, DRSizei size, DRPixelFormat fmt, const std::string& path)
	{
		if (texId <= 0) {
			return false;
		}

		GLenum pixelType = GL_RGBA;
		switch (fmt)
		{
		case drsdk::DRPIXFMT_NONE:
			break;
		case drsdk::DRPIXFMT_RED:
			pixelType = GL_RED;
			break;
		case drsdk::DRPIXFMT_YUV420P:
			break;
		case drsdk::DRPIXFMT_NV12:
			break;
		case drsdk::DRPIXFMT_NV21:
			break;
		case drsdk::DRPIXFMT_RGB:
			pixelType = GL_RGB;
			break;
		case drsdk::DRPIXFMT_RGBA:
			pixelType = GL_RGBA;
			break;
		case drsdk::DRPIXFMT_BGRA:
			pixelType = GL_BGRA;
			break;
		default:
			break;
		}

		bool bSuccess = false;
		int length = size.getArea();
		uint8_t* buffer = new uint8_t[length];
		if (buffer) {
			glBindTexture(GL_TEXTURE_2D, texId);
			glReadPixels(0, 0, size.nWidth, size.nHeight, pixelType, GL_UNSIGNED_BYTE, buffer);
			glBindTexture(GL_TEXTURE_2D, 0);

			bSuccess = DRWritePng(size, fmt, buffer, path);

			delete buffer;
		}

		

		return bSuccess;
	}
}