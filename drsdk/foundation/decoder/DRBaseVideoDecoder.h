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
	struct VideoDecoderInitParam : DRVideoStreamInfo{
		DRDecoderType decoderType;
		DRCodecId decodecId;
	};
	class IDRBaseVideoDecoder
	{
	public:
		IDRBaseVideoDecoder(const std::string& id) : m_id(id){};
		~IDRBaseVideoDecoder() {};

		virtual DRResult init(const VideoDecoderInitParam& param) = 0;

		virtual std::shared_ptr<IDRVideoFrame> decode(std::shared_ptr<IDRBasePacket> pkt) = 0;

	private:
		DRDecoderType m_type = DRDecoderType::DRDECODER_TYPE_FFMPEG_SW;
		std::string m_id;
	};
}

#endif // DRSDK_BASE_DECODER_H