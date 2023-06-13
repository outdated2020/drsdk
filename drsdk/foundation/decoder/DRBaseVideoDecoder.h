#ifndef DRSDK_BASE_DECODER_H
#define DRSDK_BASE_DECODER_H

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include "DRBasePacket.h"
#include "DRBaseVideoFrame.h"
#include "DRMediaInfoDef.h"

#include <string>
#include <memory>

namespace drsdk
{
	struct VideoDecoderInitParam{
		AVCodecParameters* codecpar = nullptr;
		DRDecodeType decoderType = DRDECODE_VIDEO_TYPE_AUTO;
		void* m_hWnd = nullptr;
	};
	class IDRBaseVideoDecoder
	{
	public:
		IDRBaseVideoDecoder(const std::string& id) : m_id(id){};
		virtual ~IDRBaseVideoDecoder() {};

		virtual DRResult init(const VideoDecoderInitParam &param) = 0;

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame> &frame, int64_t timeout = 500000) = 0;

		virtual bool isHWDecoder() { return false; }

	private:
		DRDecodeType m_type = DRDecodeType::DRDECODE_VIDEO_TYPE_FFMPEG_SW;
		std::string m_id;
	};
}

#endif // DRSDK_BASE_DECODER_H