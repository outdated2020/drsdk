#ifndef DR_VIDEO_FRAME
#define DR_VIDEO_FRAME

extern "C" {
#include "libavcodec/avcodec.h"
}

#include <memory>
#include "DRBasicDef.h"
#include "DRBaseAllocater.h"
#include "DRDecoderBasicDef.h"

namespace drsdk {

	struct DRImageBuffer{
		uint8_t* data[4] = {nullptr, nullptr, nullptr, nullptr};
		int pitch[4] = {0,0,0,0};
	};

	class IDRVideoFrame;
	class IDRVideoFrame
	{
	public:
		IDRVideoFrame() {};
		virtual ~IDRVideoFrame() {};

		virtual DRResult getImageBuffer(DRImageBuffer &buf) = 0;

		virtual int64_t getDecodeTime() = 0;

		virtual int64_t getPresentTime() = 0;

		virtual DRPixelFormat getPixelFormat() const = 0;

		//从GPU纹理下行到内存
		virtual DRResult downLinkToMemory(std::shared_ptr<IDRVideoFrame> &pFrame) = 0;
	private:
		DRPixelFormat m_pixFmt = DRPIXFMT_NONE;
		DRSizei m_frameSize{ 0,0 };
		int64_t m_dts = 0;
		int64_t m_pts = 0;

		std::shared_ptr<IDRBaseAllocater> m_pAllocator = nullptr;
	};
}

#endif // !DR_VIDEO_FRAME
