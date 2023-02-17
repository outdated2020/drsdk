#include "DRFFMpegHwVideoDecoder.h"
#include "DRFFmpegVideoFrame.h"
#include "DRLog.h"
extern "C"
{
#include "libavutil/hwcontext.h"
}

#include <chrono>

std::map<AVCodecContext*, AVPixelFormat> pixfmtMap;

static enum AVPixelFormat get_hw_format(AVCodecContext* ctx,
	const enum AVPixelFormat* pix_fmts)
{
	const enum AVPixelFormat* p;

	auto iter = pixfmtMap.find(ctx);
	if (iter != pixfmtMap.end()) {
		for (p = pix_fmts; *p != -1; p++) {
			if (*p == iter->second) {
				return *p;
			}
		}
	}

	return AV_PIX_FMT_NONE;
}


namespace drsdk
{
	DRFFmpegHwVideoDecoder::DRFFmpegHwVideoDecoder(const std::string& id)
		:IDRBaseVideoDecoder(id)
	{
	}

	DRFFmpegHwVideoDecoder::~DRFFmpegHwVideoDecoder()
	{
	}

	DRResult DRFFmpegHwVideoDecoder::init(const AVCodecParameters* codecpar, DRDecodeType hwType)
	{
		if (hwType <= DRDECODE_VIDEO_TYPE_FFMPEG_SW) {
			return DRR_INVALID_PARAM;
		}

		AVHWDeviceType type = AV_HWDEVICE_TYPE_NONE;
		switch (hwType) {
		case DRDECODE_VIDEO_TYPE_DXVA2:
			type = AV_HWDEVICE_TYPE_DXVA2;
			break;
		case DRDECODE_VIDEO_TYPE_DX11:
			type = AV_HWDEVICE_TYPE_D3D11VA;
			break;
		case DRDECODE_VIDEO_TYPE_CUDA:
			type = AV_HWDEVICE_TYPE_CUDA;
			break;
		case DRDECODE_VIDEO_TYPE_QSV:
			type = AV_HWDEVICE_TYPE_QSV;
			break;
		}

		m_pFFCodec = avcodec_find_decoder(codecpar->codec_id);
		if (!m_pFFCodec) {
			return DRR_CODER_ERROR;
		}

		for (int i = 0;; i++) {
			const AVCodecHWConfig* config = avcodec_get_hw_config(m_pFFCodec, i);
			if (!config) {
				return DRR_HW_UNSUPPORT;
			}
			if (config->methods & AV_CODEC_HW_CONFIG_METHOD_HW_DEVICE_CTX && config->device_type == type) {
				m_hwPixFmt = config->pix_fmt;
				break;
			}
		}

		if (!(m_pFFCodecCtx = avcodec_alloc_context3(m_pFFCodec))) {
			return DRR_CODER_ERROR;
		}

		avcodec_parameters_to_context(m_pFFCodecCtx, codecpar);

		m_pFFCodecCtx->get_format = get_hw_format;

		initHwDecoder(type);

		avcodec_open2(m_pFFCodecCtx, m_pFFCodec, nullptr);

		pixfmtMap.insert(std::make_pair(m_pFFCodecCtx, m_hwPixFmt));

		return DRResult();
	}

	DRResult DRFFmpegHwVideoDecoder::decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout)
	{
		frame = nullptr;

		auto avpkt = pkt->getAVPacket();

		auto ret = avcodec_send_packet(m_pFFCodecCtx, avpkt);

		AVFrame* avfrm = av_frame_alloc();

		if (ret >= 0) {
			ret = avcodec_receive_frame(m_pFFCodecCtx, avfrm);
		}

		if (ret == AVERROR(EAGAIN) || ret == AVERROR_EOF) {
			return DRR_NEED_MORE_DATA;
		}
		else if (ret < 0) {
			char buf[128] = { 0 };
			av_make_error_string(buf, 128, ret);
			LOG_ERROR("avcodec_receive_frame %s", buf
			);
			return DRR_INVALID_STATE;
		}
		else if (ret == 0) {
			DRFFmpegVideoFrameParam param;
			param.allocator = nullptr;
			param.fmt = DRPixelFormat::DRPIXFMT_YUV420P;
			param.size = { avfrm->width, avfrm->height };
			auto videoFrame = std::make_shared<DRFFmpegVideoFrame>(&param);
			videoFrame->refFFmpegFrame(avfrm);
			av_frame_free(&avfrm);

			retriveData(videoFrame);
			frame = videoFrame;
		}

		return DRR_OK;
	}


	DRResult DRFFmpegHwVideoDecoder::initHwDecoder(AVHWDeviceType type)
	{
		int ret = 0;
		if ((ret = av_hwdevice_ctx_create(&m_pHwDevCtx, type, nullptr, nullptr, 0)) < 0) {
			return DRR_CODER_ERROR;
		}

		m_pFFCodecCtx->hw_device_ctx = av_buffer_ref(m_pHwDevCtx);

		return DRR_OK;
	}

	DRResult DRFFmpegHwVideoDecoder::retriveData(std::shared_ptr<DRFFmpegVideoFrame> frame)
	{
		auto now = std::chrono::steady_clock::now();
		auto avframe = frame->getAVFrame();

		auto sw_frame = av_frame_alloc();
		int ret = av_hwframe_transfer_data(sw_frame, avframe, 0);

		if (ret < 0) {
			return DRR_INVALID_STATE;
		}


		auto newPixFmt = DRPixelFormat::DRPIXFMT_NONE;
		switch (sw_frame->format)
		{
		case AV_PIX_FMT_NV12:
			newPixFmt = DRPixelFormat::DRPIXFMT_NV12;
			break;
		default:
			break;
		}

		frame->updatePixelFormat(newPixFmt);

		sw_frame->pts = avframe->pts;
		
		frame->refFFmpegFrame(sw_frame);

		LOG_INFO("retrive data cost time: %d", std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - now).count());

		return DRResult();
	}
}