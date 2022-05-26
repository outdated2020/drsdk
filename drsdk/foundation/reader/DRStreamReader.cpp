#include "DRStreamReader.h"
#include "DRFFmpegDemuxer.h"
#include "DRFFMpegSwVideoDecoder.h"
#include "DRFFMpegHwVideoDecoder.h"
#include "DRLog.h"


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
			return DRR_INVALID_STATE;
		}

		frame = decodeOneFrame();

		return DRR_OK;
	}

	DRResult DRStreamReader::getSeekFrame(int64_t timestamp, std::shared_ptr<IDRVideoFrame>& frame)
	{
		throw std::logic_error("The method or operation is not implemented.");
	}

	DRResult DRStreamReader::initDecoder(std::shared_ptr<IDRBasePacket>& pkt)
	{
		if (m_pDecoder) {
			return DRR_OK;
		}

		//m_pDecoder = std::make_shared<DRFFmpegSwVideoDecoder>("decoder_1");
		m_pDecoder = std::make_shared<DRFFmpegHwVideoDecoder>("decoder_1");
		auto demuxer = pkt->getDemuxer();
		
		m_pDecoder->init(demuxer->getDecodeParam(pkt->streamIndex()), DRDECODE_VIDEO_TYPE_DX11);
		//m_pDecoder->init(demuxer->getDecodeParam(pkt->streamIndex()), DRDECODE_VIDEO_TYPE_FFMPEG_SW);

		return DRR_OK;
	}

	std::shared_ptr<IDRVideoFrame> DRStreamReader::decodeOneFrame()
	{
		//for now: hard code
		std::shared_ptr<IDRVideoFrame> frame;

		while (true) {
			std::shared_ptr<IDRBasePacket> pkt = nullptr;
			auto ret = m_pDemuxer->getNextPacket(DRPacketType::DRPACKET_VIDEO, pkt);
			if (ret != DRR_OK) {
				break;
			}

			if (!m_pDecoder) {
				initDecoder(pkt);
			}

			ret = m_pDecoder->decode(pkt, frame);
			if (ret == DRR_NEED_MORE_DATA) {
				continue;
			}
			else if (ret == DRR_OK) {
				break;
			}
		}


		return frame;
	}

}