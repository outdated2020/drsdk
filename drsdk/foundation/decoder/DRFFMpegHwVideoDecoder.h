#ifndef DRSDK_FFMPEG_HW_VIDEO_DECODER_H
#define DRSDK_FFMPEG_HW_VIDEO_DECODER_H

#include "DRBaseVideoDecoder.h"
#include "DRFFmpegVideoFrame.h"
extern "C"
{
#include "libavcodec/avcodec.h"
}

namespace drsdk
{
	class DRFFmpegHwVideoDecoder : public IDRBaseVideoDecoder
	{
	public:
		DRFFmpegHwVideoDecoder(const std::string& id);
		virtual ~DRFFmpegHwVideoDecoder();

		virtual DRResult init(const AVCodecParameters* codecpar, DRDecodeType hwType = DRDECODE_VIDEO_TYPE_AUTO);

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout = 500000) override;

		virtual bool isHWDecoder() override { return true; }

	private:
		DRResult initHwDecoder(AVHWDeviceType type = AV_HWDEVICE_TYPE_NONE);

		DRResult retriveData(std::shared_ptr<DRFFmpegVideoFrame> frame);

	private:
		AVCodecContext* m_pFFCodecCtx = nullptr;
		AVCodec* m_pFFCodec = nullptr;
		AVPixelFormat m_hwPixFmt;
		AVBufferRef* m_pHwDevCtx = nullptr;
	};
}

#endif //DRSDK_FFMPEG_HW_VIDEO_DECODER_H