#include "DRFFmpegDemuxer.h"

namespace drsdk
{
	DRFFmpegDemuxer::DRFFmpegDemuxer()
	{
	}
	DRFFmpegDemuxer::~DRFFmpegDemuxer()
	{
		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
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

		int videoIndex = 0, audioIndex = 0;
		for (int i = 0; i < m_fmtCtx->nb_streams; i++) {
			AVStream* stream = m_fmtCtx->streams[i];
			if (stream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
				DRVideoStreamInfo info;
				//info.bitRate = stream->;
				info.width = stream->codecpar->width;
				info.height = stream->codecpar->height;
				
				this->addVideoInfo(videoIndex++, info);
			}
		}

		return DRR_OK;
	}
	DRResult DRFFmpegDemuxer::getMediaInfo(DRAVMediaInfo& mediaInfo)
	{
		return DRResult();
	}

	DRResult DRFFmpegDemuxer::getNextPacket(DRPacketType type, int streamIndex, std::shared_ptr<IDRBasePacket>& packet)
	{

		return DRResult();
	}

	DRResult DRFFmpegDemuxer::getSeekPacket(DRPacketType type, int streamIndex, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet)
	{
		return DRResult();
	}

}
