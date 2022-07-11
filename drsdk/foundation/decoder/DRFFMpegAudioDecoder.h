#ifndef DRSDK_FFMPEG_AUDIO_DECODER
#define DRSDK_FFMPEG_AUDIO_DECODER

#include <memory>
#include "DRBasicDef.h"
#include "DRBasePacket.h""
#include "DRBaseAudioFrame.h"
extern "C"
{
#include "libavcodec/avcodec.h"
}

namespace drsdk
{
	

	class DRFFMpegAudioDecoder
	{
	public:
		DRFFMpegAudioDecoder();

		~DRFFMpegAudioDecoder();

		virtual DRResult init(const AVCodecParameters* codecpar, DRDecodeType hwType = DRDECODE_VIDEO_TYPE_AUTO) = 0;

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRVideoFrame>& frame, int64_t timeout = 500000) = 0;
	};
}

#endif //DRSDK_FFMPEG_AUDIO_DECODER