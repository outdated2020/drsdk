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

		virtual DRResult init(const VideoDecoderInitParam& param) override;

		virtual std::shared_ptr<IDRVideoFrame> decode(std::shared_ptr<IDRBasePacket> pkt) override;

	private:
		AVCodecContext* m_pFFCodecCtx = nullptr;
		AVCodec* m_pFFCodec = nullptr;
	};
}

#endif // DRSDK_FFMPEG_SW_DECODER_H