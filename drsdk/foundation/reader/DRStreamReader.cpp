#include "DRStreamReader.h"
#include "DRFFmpegDemuxer.h"
#include "DRFFMpegSwVideoDecoder.h"

namespace drsdk
{
	DRStreamReader::DRStreamReader()
	{

	}

	DRStreamReader::~DRStreamReader()
	{

	}

	DRResult DRStreamReader::open(const std::string& url)
	{
		if (m_pDemuxer && m_pDemuxer->getUrl() == url) {
			return DRR_OK;
		}

		m_pDemuxer = nullptr;
		m_pDemuxer = std::make_shared<DRFFmpegDemuxer>();
		return m_pDemuxer->open(url);
	}

	DRResult DRStreamReader::getNextFrame(std::shared_ptr<IDRVideoFrame>& frame)
	{
		if (!m_pDemuxer) {
			return DRR_INVALID_DEMUXER;
		}

		std::shared_ptr<IDRBasePacket> pkt = nullptr;
		m_pDemuxer->getNextPacket(DRPacketType::DRPACKET_VIDEO, pkt);
		auto result = decodeOneFrame(pkt);

		return DRR_OK;
	}

	DRResult DRStreamReader::getSeekFrame(int64_t timestamp, std::shared_ptr<IDRVideoFrame>& frame)
	{
		throw std::logic_error("The method or operation is not implemented.");
	}

	std::shared_ptr<IDRVideoFrame> DRStreamReader::decodeOneFrame(const std::shared_ptr<IDRBasePacket>& pkt)
	{
		std::shared_ptr<IDRVideoFrame> frame;

		//for now: hard code
		if (!m_pDecoder) {
			m_pDecoder = std::make_shared<DRFFmpegSwVideoDecoder>("decoder_1");
			VideoDecoderInitParam initParam;
			//m_pDecoder->init()
		}

		return frame;
	}

}