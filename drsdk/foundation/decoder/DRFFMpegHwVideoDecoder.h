#ifndef DRSDK_FFMPEG_HW_VIDEO_DECODER_H
#define DRSDK_FFMPEG_HW_VIDEO_DECODER_H

#include "DRBaseVideoDecoder.h"
#include "DRFFmpegVideoFrame.h"
extern "C"
{
#include "libavcodec/avcodec.h"
#include "libavutil/hwcontext.h"
}
#if WIN32
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#endif

namespace drsdk
{
	class DRFFmpegHwVideoDecoder : public IDRBaseVideoDecoder
	{
	public:
		DRFFmpegHwVideoDecoder(const std::string& id);
		virtual ~DRFFmpegHwVideoDecoder();

		virtual DRResult init(const VideoDecoderInitParam& param);

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout = 500000) override;

		virtual bool isHWDecoder() override { return true; }

	private:
		DRResult initHwDecoder(void* wnd, AVHWDeviceType type = AV_HWDEVICE_TYPE_NONE);

		DRResult retriveData(std::shared_ptr<DRFFmpegVideoFrame> frame);

	private:
		AVCodecContext* m_pFFCodecCtx = nullptr;
		const AVCodec* m_pFFCodec = nullptr;
		AVPixelFormat m_hwPixFmt;
		AVBufferRef* m_pHwDevBuf = nullptr;
		//AVHWDeviceContext* m_pHwDevCtx = nullptr;
		//for windows
		Microsoft::WRL::ComPtr<ID3D11Device> m_pD3d11Dev = nullptr;
		D3D_FEATURE_LEVEL m_DevFeatureLevel = D3D_FEATURE_LEVEL_1_0_CORE;
		Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_pDevCtx = nullptr;
		Microsoft::WRL::ComPtr<IDXGISwapChain> m_pSwapChain = nullptr;
	};
}

#endif //DRSDK_FFMPEG_HW_VIDEO_DECODER_H