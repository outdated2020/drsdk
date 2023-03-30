#ifndef DR_VIDEO_FRAME
#define DR_VIDEO_FRAME

#include <memory>
#include "DRBasicDef.h"
#include "DRBaseAllocator.h"
#include "DRBaseVideoFrameDef.h"

namespace drsdk {

	struct DRVideoFrameParam {
		DRPixelFormat fmt = DRPixelFormat::DRPIXFMT_NONE;
		DRSizei size = DRSizei{ 0, 0 };
		std::shared_ptr<IDRBaseAllocater> allocator = nullptr;
	};

	class IDRVideoFrame;
	class IDRVideoFrame
	{
	public:
		IDRVideoFrame(const DRVideoFrameParam* param)
			: m_pAllocator(param->allocator), m_pixFmt(param->fmt), m_frameSize(param->size){ };

		virtual ~IDRVideoFrame() {};

		virtual DRResult getImageBuffer(DRImageBuffer &buf) = 0;

		virtual int64_t getDecodeTime() = 0;

		virtual int64_t getPresentTime() = 0;

		virtual int64_t getMediaTime() const {
			return m_mediaTime;
		}

		virtual void setMediaTime(const int64_t mediaTime) {
			m_mediaTime = mediaTime;
		}

		virtual DRPixelFormat getPixelFormat() const = 0;

		virtual void updatePixelFormat(DRPixelFormat pixfmt) {
			m_pixFmt = pixfmt;
		}

		void getSize(DRSizei size) {
			m_frameSize = size;
		}

		DRSizei getFrameSize() const {
			return m_frameSize;
		}

		void setFrameIndex(int64_t frameIndex) {
			m_frameIndex = frameIndex;
		}

		int64_t getFrameIndex() const {
			return m_frameIndex;
		}

		virtual DRResult uploadHostMemoryToTexture(uint8_t* data) = 0;

	protected:
		DRPixelFormat m_pixFmt = DRPIXFMT_NONE;
		DRSizei m_frameSize{ 0,0 };
		int64_t m_dts = 0;
		int64_t m_pts = 0;
		int64_t m_mediaTime = 0;
		int64_t m_frameIndex = 0;

		std::shared_ptr<IDRBaseAllocater> m_pAllocator = nullptr;
	};
}

#endif // !DR_VIDEO_FRAME
