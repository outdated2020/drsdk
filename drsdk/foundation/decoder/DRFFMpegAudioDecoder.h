#ifndef DRSDK_FFMPEG_AUDIO_DECODER
#define DRSDK_FFMPEG_AUDIO_DECODER

#include <memory>
#include "DRBasicDef.h"
#include "DRBasePacket.h"
#include "DRBaseAudioSample.h"
#include "DRBaseAudioDecoder.h"
extern "C"
{
#include "libavcodec/avcodec.h"
}

namespace drsdk
{
	class DRFFMpegAudioDecoder : public IDRBaseAudioDecoder
	{
	public:
		DRFFMpegAudioDecoder(const std::string& id);

		virtual ~DRFFMpegAudioDecoder();

		virtual DRResult init(const AVCodecParameters* codecpar, DRDecodeType hwType = DRDECODE_AUDIO_TYPE_FFMPEG) override;

		virtual DRResult decode(std::shared_ptr<IDRBasePacket> pkt, std::shared_ptr<IDRAudioSample>& samples, int64_t timeout = 500000) override;

		virtual DRResult reset() override;

	private:
		AVCodecContext* m_pFFCodecCtx = nullptr;
		const AVCodec* m_pFFCodec = nullptr;
	};
}

#endif //DRSDK_FFMPEG_AUDIO_DECODER