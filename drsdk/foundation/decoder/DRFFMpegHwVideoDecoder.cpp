#include "DRFFMpegHwVideoDecoder.h"
#include "DRLog.h"
extern "C" {
#include "libavutil/hwcontext_d3d11va.h"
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
		if (m_pHwDevBuf) {
			av_buffer_unref(&m_pHwDevBuf);
			m_pHwDevBuf = nullptr;
		}

		if (m_pFFCodecCtx) {
			avcodec_free_context(&m_pFFCodecCtx);
			m_pFFCodecCtx = nullptr;
		}

		if (m_pD3d11Dev) {
			m_pD3d11Dev->Release();
		}
	}

	DRResult DRFFmpegHwVideoDecoder::init(const VideoDecoderInitParam& param)
	{
		if (param.decoderType <= DRDECODE_VIDEO_TYPE_FFMPEG_SW) {
			return DRR_INVALID_PARAM;
		}

		AVHWDeviceType type = AV_HWDEVICE_TYPE_NONE;
		switch (param.decoderType) {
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

		m_pFFCodec = avcodec_find_decoder(param.codecpar->codec_id);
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

		avcodec_parameters_to_context(m_pFFCodecCtx, param.codecpar);

		m_pFFCodecCtx->get_format = get_hw_format;

		initHwDecoder(param.m_hWnd, type);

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


	DRResult DRFFmpegHwVideoDecoder::initHwDecoder(void* wnd, AVHWDeviceType type)
	{
		if (wnd == nullptr) {
			int ret = 0;
			if ((ret = av_hwdevice_ctx_create(&m_pHwDevBuf, type, nullptr, nullptr, 0)) < 0) {
				return DRR_CODER_ERROR;
			}
		}
		else {
			m_pHwDevBuf = av_hwdevice_ctx_alloc(type);
			auto deviceContext = reinterpret_cast<AVHWDeviceContext*>(m_pHwDevBuf->data);
			auto d3d11DeviceContext = reinterpret_cast<AVD3D11VADeviceContext*>(deviceContext->hwctx);
			
			UINT deviceFlag = 0;
#ifdef _DEBUG
			deviceFlag |= D3D11_CREATE_DEVICE_DEBUG;
#endif
			D3D_FEATURE_LEVEL featureLevel[] = {
				D3D_FEATURE_LEVEL_11_0,
				D3D_FEATURE_LEVEL_11_1,
			};
			auto hr = D3D11CreateDevice(
				nullptr,
				D3D_DRIVER_TYPE_HARDWARE,
				nullptr,
				deviceFlag,
				featureLevel,
				ARRAYSIZE(featureLevel),
				D3D11_SDK_VERSION,
				m_pD3d11Dev.GetAddressOf(),
				&m_DevFeatureLevel,
				m_pDevCtx.GetAddressOf()
			);
			if (FAILED(hr)) {
				DRLOGE("D3D11CreateDevice error, ret = %lld", hr);
				return DRR_INVALID_PARAM;
			}

			//IDXGIDevice* pDXGIDevice = nullptr;
			//hr = m_pD3d11Dev->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&pDXGIDevice));
			//if (FAILED(hr)) {
			//	DRLOGE("QueryInterface IDXGIDevice failed, ret = %d", hr);
			//	return DRR_INVALID_PARAM;
			//}

			//IDXGIAdapter* pDXGIAdapter = nullptr;
			//hr = pDXGIAdapter->GetParent(__uuidof(IDXGIAdapter), reinterpret_cast<void**>(&pDXGIAdapter));
			//if (FAILED(hr)) {
			//	DRLOGE("QueryInterface IDXGIAdapter failed, ret = %d", hr);
			//	return DRR_INVALID_PARAM;
			//}

			//IDXGIFactory2* pIDXGIFactory = nullptr;
			//pDXGIAdapter->GetParent(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&pIDXGIFactory));
			//if (FAILED(hr)) {
			//	DRLOGE("QueryInterface IDXGIFactory2 failed, ret = %d", hr);
			//	return DRR_INVALID_PARAM;
			//}

			d3d11DeviceContext->device = m_pD3d11Dev.Get();
			d3d11DeviceContext->device_context = m_pDevCtx.Get();
			m_pD3d11Dev->AddRef();
			m_pDevCtx->AddRef();
			av_hwdevice_ctx_init(m_pHwDevBuf);

			m_pFFCodecCtx->opaque = m_pHwDevBuf;
		}

		m_pFFCodecCtx->hw_device_ctx = av_buffer_ref(m_pHwDevBuf);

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