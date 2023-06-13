#ifndef DRSDK_OPENGL_VIDEO_FRAME_ALLOCATOR_H
#define DRSDK_OPENGL_VIDEO_FRAME_ALLOCATOR_H

#include <mutex>
#include <vector>
#include "DRBaseAllocator.h"

namespace drsdk
{
	struct DROpenGLTextureInfo 
	{
		unsigned int texId = 0;
		int width = 0;
		int height = 0;
		DRPixelFormat fmt = DRPixelFormat::DRPIXFMT_NONE;
		bool bUsed = false;

		bool operator==(const DROpenGLTextureInfo& other) {
			return width == other.width && height == other.height && fmt == other.fmt && bUsed == other.bUsed;
		}
	};

	

	class DROpenGLVideoFrameAllocator : public IDRBaseAllocater
	{
	public:
		DROpenGLVideoFrameAllocator();

		~DROpenGLVideoFrameAllocator();

		virtual std::shared_ptr<IDRVideoFrame> allocVideoFrameBuffer(DRPixelFormat pixfmt, DRSizei size, const uint8_t* buffer) override;

		virtual DRResult deallocVideoFrameBuffer(IDRVideoFrame* frame) override;

		virtual DRResult clearVideoFrames() override;

	private:
		unsigned int createOpenGLTexture(DRPixelFormat pixfmt, DRSizei size, const uint8_t* buffer);

	private:
		std::mutex m_mtx;
		std::vector<DROpenGLTextureInfo> m_texPool;
	};
}

#endif // DRSDK_OPENGL_VIDEO_FRAME_ALLOCATOR_H