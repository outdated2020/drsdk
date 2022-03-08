#include "DRFFMpegSwVideoDecoder.h"
#include "DRMediaHelper.h"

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

	DRResult DRFFmpegSwVideoDecoder::init(const VideoDecoderInitParam& param)
	{
		if (m_pFFCodecCtx) {
			avcodec_close(m_pFFCodecCtx);
			avcodec_free_context(&m_pFFCodecCtx);
			m_pFFCodecCtx = nullptr;
		}

		m_pFFCodec = avcodec_find_decoder(convertToAVCodecId(param.decodecId));
		if (!m_pFFCodec) {
			return DRR_INVALID_DECODER;
		}

		m_pFFCodecCtx = avcodec_alloc_context3(m_pFFCodec);
		if (!m_pFFCodecCtx) {
			return DRR_INVALID_DECODER;
		}

		
	}

	std::shared_ptr<drsdk::IDRVideoFrame> DRFFmpegSwVideoDecoder::decode(std::shared_ptr<IDRBasePacket> pkt)
	{
		return nullptr;
	}

}