#include "DRFFMpegAudioDecoder.h"
#include "DRFFMpegAudioSample.h"
#include "DRLog.h"

namespace drsdk
{
	DRFFMpegAudioDecoder::DRFFMpegAudioDecoder(const std::string& id)
		:IDRBaseAudioDecoder(id)
	{
	}

	DRFFMpegAudioDecoder::~DRFFMpegAudioDecoder()
	{
		if (m_pFFCodecCtx) {
			avcodec_free_context(&m_pFFCodecCtx);
			m_pFFCodec = nullptr;
		}
	}

	DRResult DRFFMpegAudioDecoder::init(const AVCodecParameters* codecpar, DRDecodeType hwType)
	{
		if (hwType != DRDECODE_AUDIO_TYPE_FFMPEG) {
			return DRR_INVALID_PARAM;
		}

		if (m_pFFCodecCtx) {
			//avcodec_close(m_pFFCodecCtx);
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

	DRResult DRFFMpegAudioDecoder::decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRAudioSample>& samples, int64_t timeout)
	{
		samples = nullptr;

		auto avpkt = pkt->getAVPacket();

		auto ret = avcodec_send_packet(m_pFFCodecCtx, avpkt);
		if (ret < 0) {
			LOG_WARN("avcodec_send_packet error, ret = %d", ret);
			return DRR_INVALID_STATE;
		}

		AVFrame* avFrm = av_frame_alloc();

		ret = avcodec_receive_frame(m_pFFCodecCtx, avFrm);
		if (ret < 0) {
			LOG_WARN("avcodec_receive_frame error, ret = %d", ret);
			return DRR_INVALID_PARAM;
		}

		if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
			av_frame_free(&avFrm);
			return DRR_NEED_MORE_DATA;
		}
		else if (ret == 0) {
			auto ffSamples = std::make_shared<DRFFMpegAudioSamples>();
			ffSamples->refFFMpegSample(avFrm);
			av_frame_free(&avFrm);
			samples = ffSamples;
			return DRR_OK;
		}


		return DRR_FAIL;
	}

	DRResult DRFFMpegAudioDecoder::reset()
	{
		return DRResult();
	}
}