#include <algorithm>
#include "DROpenGLVideoFrameAllocator.h"
#include "DROpenGLVideoFrame.h"
#include "glad/glad.h"

namespace drsdk
{
	DROpenGLVideoFrameAllocator::DROpenGLVideoFrameAllocator()
	{
	}

	DROpenGLVideoFrameAllocator::~DROpenGLVideoFrameAllocator()
	{
		for (auto& iter : m_texPool) {
			glDeleteBuffers(1, &iter.texId);
		}
		m_texPool.clear();
	}

	DRResult DROpenGLVideoFrameAllocator::deallocVideoFrameBuffer(IDRVideoFrame* frame)
	{
		if (!frame) {
			return DRR_OK;
		}

		auto glFrame = static_cast<DROpenGLVideoFrame*>(frame);
		auto size = glFrame->getFrameSize();
		auto fmt = glFrame->getPixelFormat();
		auto texId = glFrame->getTextureId();
		auto iter = std::find_if(m_texPool.begin(), m_texPool.end(), [&size, &fmt, &texId](const DROpenGLTextureInfo& info) {
			return info.bUsed && info.texId == texId && info.width == size.nWidth && info.height == size.nHeight && info.fmt == fmt;
			});
		if (iter != m_texPool.end()) {
			iter->bUsed = false;
		}
		else {
			DROpenGLTextureInfo reqInfo{ texId, size.nWidth, size.nHeight, fmt, false };
			m_texPool.emplace_back(reqInfo);
		}
		glFrame->setTextureId(-1);

		return DRR_OK;
	}

	DRResult DROpenGLVideoFrameAllocator::clearVideoFrames()
	{
		for (auto& iter : m_texPool) {
			glDeleteBuffers(1, &iter.texId);
		}
		m_texPool.clear();

		return DRR_OK;
	}

	unsigned int DROpenGLVideoFrameAllocator::createOpenGLTexture(DRPixelFormat pixfmt, DRSizei size, const uint8_t* buffer)
	{
		unsigned int id = 0;
		glGenBuffers(1, &id);

		GLenum format = GL_NONE;
		GLenum type = GL_UNSIGNED_BYTE;
		switch (pixfmt){
		case drsdk::DRPIXFMT_RED:
			format = GL_RED;
			break;
		case drsdk::DRPIXFMT_RED16:
			format = GL_R16;
			type = GL_UNSIGNED_SHORT;
			break;
		case drsdk::DRPIXFMT_NONE:
		case drsdk::DRPIXFMT_YUV420P:
		case drsdk::DRPIXFMT_NV12:
		case drsdk::DRPIXFMT_NV21:
			break;
		case drsdk::DRPIXFMT_RGB:
			format = GL_RGB;
			break;
		case drsdk::DRPIXFMT_RED_ALPHA:
			format = GL_LUMINANCE_ALPHA;
			break;
		case drsdk::DRPIXFMT_RED_ALPHA16:
			format = GL_RG16;
			type = GL_UNSIGNED_SHORT;
			break;
		case drsdk::DRPIXFMT_RGBA:
			format = GL_RGBA;
			break;
		case drsdk::DRPIXFMT_BGRA:
			format = GL_BGRA;
			break;
		default:
			break;
		}

		glBindTexture(GL_TEXTURE_2D, id);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		if (buffer) {
			glTexImage2D(GL_TEXTURE_2D, 0, format, size.nWidth, size.nHeight, 0, format, type, buffer);
		}
		else {
			glTexImage2D(GL_TEXTURE_2D, 0, format, size.nWidth, size.nHeight, 0, format, type, nullptr);
		}

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glBindTexture(GL_TEXTURE_2D, 0);

		return id;
	}

	std::shared_ptr<IDRVideoFrame> drsdk::DROpenGLVideoFrameAllocator::allocVideoFrameBuffer(DRPixelFormat pixfmt, DRSizei size, const uint8_t* buffer)
	{		
		DROpenGLTextureInfo reqInfo{ (unsigned int)-1, size.nWidth, size.nHeight, pixfmt, false };
		auto iter = std::find_if(m_texPool.begin(), m_texPool.end(), [&reqInfo](const DROpenGLTextureInfo& info) {
			return info.height == reqInfo.height && info.width == reqInfo.width && info.fmt == reqInfo.fmt && !info.bUsed;
			});

		DROpenGLVideoFrameParam param;
		param.allocator = this->shared_from_this();
		param.fmt = pixfmt;
		param.size = size;
		if (iter != m_texPool.end()) {
			iter->bUsed = true;
			param.texId = iter->texId;
		}
		else {
			if (auto id = createOpenGLTexture(pixfmt, size, buffer)) {
				param.texId = id;
				reqInfo.bUsed = true;
				reqInfo.texId = id;
				m_texPool.emplace_back(reqInfo);
			}
			else {
				return nullptr;
			}
		}

		auto glFrame = std::make_shared<DROpenGLVideoFrame>(&param);
		return std::dynamic_pointer_cast<IDRVideoFrame>(glFrame);
	}
}
