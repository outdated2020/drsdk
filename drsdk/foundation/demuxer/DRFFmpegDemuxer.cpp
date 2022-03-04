#include "DRFFmpegDemuxer.h"
#include "DRMediaHelper.h"
#include "DRFFMpegPacket.h"

namespace drsdk
{
	DRFFmpegDemuxer::DRFFmpegDemuxer()
	{
		m_pTmpPkt = av_packet_alloc();
	}
	DRFFmpegDemuxer::~DRFFmpegDemuxer()
	{
		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
		}

		if (m_pTmpPkt) {
			av_packet_free(&m_pTmpPkt);
			m_pTmpPkt = nullptr;
		}
	}
	DRResult DRFFmpegDemuxer::open(const std::string& mediaPath, int64_t probeTime)
	{
		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
			m_fmtCtx = nullptr;
		}

		int ret = avformat_open_input(&m_fmtCtx, mediaPath.c_str(), nullptr, nullptr);
		if (ret < 0) {
			return DRR_FILES_NO_EXIST;
		}

		m_fmtCtx->max_analyze_duration = probeTime;
		ret = avformat_find_stream_info(m_fmtCtx, nullptr);
		if (ret < 0) {
			return DRR_FAIL;
		}

		int streamIndex = 0;
		for (int i = 0; i < m_fmtCtx->nb_streams; i++) {
			AVStream* stream = m_fmtCtx->streams[i];
			if (stream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
				DRVideoStreamInfo info;
				info.width = stream->codecpar->width;
				info.height = stream->codecpar->height;
				info.codecId = convertFromAVCodecId(stream->codecpar->codec_id);
				
				this->addVideoInfo(streamIndex++, info);
			}
			else if (stream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
				DRAudioStreamInfo info;
				info.codecId = convertFromAVCodecId(stream->codecpar->codec_id);
				info.channelNum = stream->codecpar->channels;
				info.bitRate = stream->codecpar->format;

				this->addAudioInfo(streamIndex++, info);
			}
		}

		return DRR_OK;
	}
	DRResult DRFFmpegDemuxer::getMediaInfo(DRAVMediaInfo& mediaInfo) const
	{
		mediaInfo = m_mediaInfo;
		return DRR_OK;
	}

	DRResult DRFFmpegDemuxer::getNextPacket(DRPacketType type, std::shared_ptr<IDRBasePacket>& packet)
	{
		

		return DRR_OK;
	}

	DRResult DRFFmpegDemuxer::getSeekPacket(DRPacketType type, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet)
	{
		return DRResult();
	}

	DRResult DRFFmpegDemuxer::getPacket()
	{
		if (!m_fmtCtx) {
			return DRR_NOT_INIT;
		}

		for (int i = 0; i < 10; i++) {
			AVPacket* pkt = av_packet_alloc();
			auto ret = av_read_frame(m_fmtCtx, pkt);
			if (ret < 0) {
				return DRR_READ_PACKET_ERROR;
			}

			if (pkt->stream_index == m_targetVideoIndex) {
				m_vPktQueue.push(pkt);
			}
			else if (pkt->stream_index == m_targetAudioIndex) {
				m_aPktQueue.push(pkt);
			}
		}
		return DRResult();
	}

}
