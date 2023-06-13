#include <chrono>
#include "DRStreamReader.h"
#include "DRFFmpegDemuxer.h"
#include "DRFFMpegSwVideoDecoder.h"
#include "DRFFMpegHwVideoDecoder.h"
#include "DRLog.h"

bool enableHWDecode(AVPixelFormat fmt) {
	bool bEnable = false;
	switch (fmt)
	{
	case AV_PIX_FMT_YUV420P:
		bEnable = true;
	default:
		break;
	}

	return bEnable;
}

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

	DRResult DRStreamReader::getOrCreateDecoder(bool bEnableHWDecoder)
	{
		if (m_pDecoder) {
			return DRR_OK;
		}

		//auto demuxer = pkt->getDemuxer();

		VideoDecoderInitParam param;
		param.codecpar = m_pDemuxer->getDecodeParam(DRMEDIA_VIDEO);
		param.m_hWnd = m_hWnd;

		if (bEnableHWDecoder) {
			m_pDecoder = std::make_shared<DRFFmpegHwVideoDecoder>("decoder_1");
			param.decoderType = DRDECODE_VIDEO_TYPE_DX11;
			m_pDecoder->init(param);
		}
		else {
			m_pDecoder = std::make_shared<DRFFmpegSwVideoDecoder>("decoder_1");
			param.decoderType = DRDECODE_VIDEO_TYPE_FFMPEG_SW;
			m_pDecoder->init(param);
		}
		//m_pDecoder = std::make_shared<DRFFmpegSwVideoDecoder>("decoder_1");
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
				getOrCreateDecoder(false);
			}

			ret = m_pDecoder->decode(pkt, frame);
			if (ret == DRR_NEED_MORE_DATA) {
				std::this_thread::sleep_for(std::chrono::milliseconds(2));
				continue;
			} else if (ret == DRR_OK) {
				break;
			}
			else if (ret == DRR_INVALID_STATE) {
				if (m_pDecoder->isHWDecoder()) {
					m_pDecoder = nullptr;
					getOrCreateDecoder(false);
					m_pDecoder->decode(pkt, frame);
				}
			}
		}

		if (frame) {
			auto timeRational = m_pDemuxer->convertToDRTimeBase(0, frame->getPresentTime());
			frame->setMediaTime(timeRational.num);
		}

		return frame;
	}

}