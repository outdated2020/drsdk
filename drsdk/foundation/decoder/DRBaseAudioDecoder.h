#ifndef DRSDK_BASE_AUDIO_DECODER_H
#define DRSDK_BASE_AUDIO_DECODER_H

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include "DRBasePacket.h"
#include "DRBaseAudioSample.h"

#include "DRMediaInfoDef.h"

#include <string>
#include <memory>

namespace drsdk
{
	class IDRBaseAudioDecoder
	{
	public:
		IDRBaseAudioDecoder(const std::string& id) : m_id(id) {};

		virtual ~IDRBaseAudioDecoder() {};

		virtual DRResult init(const AVCodecParameters* codecpar, DRDecodeType hwType = DRDECODE_VIDEO_TYPE_FFMPEG_SW) = 0;

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRAudioSample>& samples, int64_t timeout = 500000) = 0;

		virtual DRResult reset() = 0;

	private:
		DRDecodeType m_type = DRDecodeType::DRDECODE_VIDEO_TYPE_FFMPEG_SW;
		std::string m_id;
	};
}

#endif // DRSDK_BASE_AUDIO_DECODER_H