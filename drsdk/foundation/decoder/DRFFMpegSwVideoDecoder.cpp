#include "DRFFMpegSwVideoDecoder.h"
#include "DRFFmpegVideoFrame.h"
#include "DRMediaHelper.h"
#include <chrono>
#include <thread>

namespace drsdk
{
	DRFFmpegSwVideoDecoder::DRFFmpegSwVideoDecoder(const std::string& id)
		: IDRBaseVideoDecoder(id)
	{
	}

	DRFFmpegSwVideoDecoder::~DRFFmpegSwVideoDecoder()
	{
		if (m_pFFCodecCtx) {
			avcodec_free_context(&m_pFFCodecCtx);
			m_pFFCodecCtx = nullptr;
		}
	}

	DRResult DRFFmpegSwVideoDecoder::init(const AVCodecParameters* codecpar, DRDecodeType hwType)
	{
		if (hwType != DRDECODE_VIDEO_TYPE_FFMPEG_SW) {
			return DRR_INVALID_PARAM;
		}


		//TODO: ���ǲ������´���
		if (m_pFFCodecCtx) {
			avcodec_close(m_pFFCodecCtx);
			avcodec_free_context(&m_pFFCodecCtx);
			m_pFFCodecCtx = nullptr;
		}

		m_pFFCodec = avcodec_find_decoder(codecpar->codec_id);
		if (!m_pFFCodec) {
			return DRR_CODER_ERROR;
		}

		m_pFFCodecCtx = avcodec_alloc_context3(m_pFFCodec);
		if (!m_pFFCodecCtx) {
			return DRR_CODER_ERROR;
		}
		
		avcodec_parameters_to_context(m_pFFCodecCtx, codecpar);

		m_pFFCodecCtx->thread_count = 12;

		int ret = avcodec_open2(m_pFFCodecCtx, m_pFFCodec, nullptr);
		if (ret < 0) {
			return DRR_INVALID_PARAM;
		}

		return DRR_OK;
	}

	DRResult DRFFmpegSwVideoDecoder::decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout)
	{
		frame = nullptr;

		auto avpkt = pkt->getAVPacket();

		auto ret = avcodec_send_packet(m_pFFCodecCtx, avpkt);
		
		AVFrame* avfrm = av_frame_alloc();

		if (ret >= 0) {
			ret = avcodec_receive_frame(m_pFFCodecCtx, avfrm);
		}

		if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
			av_frame_free(&avfrm);
			return DRR_NEED_MORE_DATA;
		}
		else if (ret == 0) {
			DRFFmpegVideoFrameParam param;
			param.allocator = nullptr;
			param.fmt = convertFromAVPixFmt(static_cast<AVPixelFormat>(avfrm->format));
			param.size = { avfrm->width, avfrm->height };
			auto videoFrame = std::make_shared<DRFFmpegVideoFrame>(&param);
			videoFrame->refFFmpegFrame(avfrm);
			av_frame_free(&avfrm);
			frame = videoFrame;
		}

		return DRR_OK;
	}

}