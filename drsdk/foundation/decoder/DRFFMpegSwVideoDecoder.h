#ifndef DRSDK_FFMPEG_SW_DECODER_H
#define DRSDK_FFMPEG_SW_DECODER_H

#include "DRBaseVideoDecoder.h"
extern "C"
{
#include "libavcodec/avcodec.h"
}

namespace drsdk
{
	class DRFFmpegSwVideoDecoder : public IDRBaseVideoDecoder
	{
	public:
		DRFFmpegSwVideoDecoder(const std::string& id);
		virtual ~DRFFmpegSwVideoDecoder();

		virtual DRResult init(const AVCodecParameters* codecpar, DRDecodeType hwType = DRDECODE_VIDEO_TYPE_FFMPEG_SW) override;

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout = 500000) override;

	private:
		AVCodecContext* m_pFFCodecCtx = nullptr;
		AVCodec* m_pFFCodec = nullptr;

		constexpr static int MAX_VIDEO_PACKET = 20;
		constexpr static int MAX_AUDIO_PACKET = 20;
	};
}

#endif // DRSDK_FFMPEG_SW_DECODER_H