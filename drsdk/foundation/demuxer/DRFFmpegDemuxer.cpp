#include "DRFFmpegDemuxer.h"
#include "DRMediaHelper.h"
#include "DRFFMpegPacket.h"
#include "DRLog.h"
#include "DRUtils.h"
#include <memory>

namespace drsdk
{
	void log_callback(void* ptr, int level, const char* fmt, va_list vl)
	{
		static char buffer[1024] = { 0 };
		vsnprintf(buffer, 1024, fmt, vl);
		switch (level)
		{
		case AV_LOG_DEBUG:
			LOG_DEBUG("%s", buffer);
			break;
		case AV_LOG_WARNING:
			LOG_WARN("%s", buffer);
			break;
		case AV_LOG_INFO:
			LOG_INFO("%s", buffer);
			break;
		case AV_LOG_ERROR:
			LOG_ERROR("%s", buffer);
			break;
		case AV_LOG_FATAL:
			LOG_ERROR("%s", buffer);
			break;
		default:
			break;
		}
	}

	DRFFmpegDemuxer::DRFFmpegDemuxer()
	{
	}
	DRFFmpegDemuxer::~DRFFmpegDemuxer()
	{
		close();
	}
	DRResult DRFFmpegDemuxer::open(const std::string& url, int64_t probeTime)
	{
		std::lock_guard<std::mutex> lk(m_mtx);

		av_log_set_level(AV_LOG_QUIET);

		//av_log_set_callback(log_callback);

		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
			m_fmtCtx = nullptr;
		}

		int ret = avformat_open_input(&m_fmtCtx, url.c_str(), nullptr, nullptr);
		if (ret < 0) {
			return DRR_FILES_NO_EXIST;
		}

		//m_fmtCtx->max_analyze_duration = 0;
		ret = avformat_find_stream_info(m_fmtCtx, nullptr);
		if (ret < 0) {
			return DRR_FAIL;
		}

		for (int i = 0; i < m_fmtCtx->nb_streams; i++) {
			AVStream* stream = m_fmtCtx->streams[i];
			if (stream->codecpar->codec_type == AVMEDIA_TYPE_VIDEO) {
				DRVideoStreamInfo info;
				info.width = stream->codecpar->width;
				info.height = stream->codecpar->height;
				info.codecId = convertFromAVCodecId(stream->codecpar->codec_id);
				info.profile = stream->codecpar->profile;
				info.level = stream->codecpar->level;
				info.duration = stream->duration;
				info.streamIndex = i;
				info.pix_fmt = convertFromAVPixFmt(static_cast<AVPixelFormat>(stream->codecpar->format));
				if (stream->codecpar->color_space == AVColorSpace::AVCOL_SPC_BT709) {
					info.colorSpace = DRColorSpace::COLORSPACE_REC_709;
				}
				if (m_targetVideoIndex == -1) {
					m_targetVideoIndex = i;
				}
				
				this->addVideoInfo(i, info);
			}
			else if (stream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
				DRAudioStreamInfo info;
				info.codecId = convertFromAVCodecId(stream->codecpar->codec_id);
				info.channelNum = stream->codecpar->channels;
				info.bitRate = stream->codecpar->format;
				info.streamIndex = i;

				if (m_targetAudioIndex == -1) {
					m_targetAudioIndex = i;
				}

				this->addAudioInfo(i, info);
			}
		}

		m_bHasVideo = m_mediaInfo.videoInfos.size() > 0;
		m_bHasAudio = m_mediaInfo.audoInfos.size() > 0;

		return DRR_OK;
	}

	void DRFFmpegDemuxer::close()
	{
		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
		}
	}

	DRResult DRFFmpegDemuxer::getMediaInfo(DRAVMediaInfo& mediaInfo) const
	{
		mediaInfo = m_mediaInfo;
		return DRR_OK;
	}

	DRResult DRFFmpegDemuxer::getNextPacket(DRPacketType type, std::shared_ptr<IDRBasePacket>& packet)
	{
		std::lock_guard<std::mutex> lk(m_mtx);

		auto pkt = getPacket(type);

		if (pkt == nullptr) {
			packet = nullptr;
			return DRR_STREAM_EOF;
		}

		packet = std::make_shared<DRFFMpegPacket>(shared_from_this(), pkt);
		av_packet_free(&pkt);

		return DRR_OK;
	}

	DRResult DRFFmpegDemuxer::getSeekPacket(DRPacketType type, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet)
	{
		std::lock_guard<std::mutex> lk(m_mtx);

		return DRResult();
	}

	AVCodecParameters* DRFFmpegDemuxer::getDecodeParam(DRMediaType type) const
	{
		int streamIndex = 0;
		switch (type)
		{
		case drsdk::DRMEDIA_VIDEO:
			streamIndex = m_targetVideoIndex;
			break;
		case drsdk::DRMEDIA_AUDIO:
			streamIndex = m_targetAudioIndex;
			break;
		case drsdk::DRMEDIA_SUBTITLE:
			break;
		default:
			break;
		}

		if (m_fmtCtx) {
			return m_fmtCtx->streams[streamIndex]->codecpar;
		}

		return nullptr;
	}

	DRRational DRFFmpegDemuxer::convertToDRTimeBase(int streamIndex, int64_t time)
	{
		DR_ASSERT(m_fmtCtx->nb_streams > streamIndex);

		AVStream* stream = m_fmtCtx->streams[streamIndex];

		
		DRRational ret = { static_cast<int>(av_rescale_q(time, stream->time_base, {1, 1000000})), 1 };
		DRLOGW("pts=%lld, {%lld, %lld}, pts=%lld", time, stream->time_base.num, stream->time_base.den, ret.num);
		return ret;
	}

	AVPacket* DRFFmpegDemuxer::getPacket(DRPacketType type)
	{
		if (!m_fmtCtx) {
			return nullptr;
		}

		int targetIndex = 0;

		if (type == DRPacketType::DRPACKET_VIDEO) {
			targetIndex = m_targetVideoIndex;
		}
		else if (type == DRPacketType::DRPACKET_AUDIO) {
			targetIndex = m_targetAudioIndex;
		}

		AVPacket* pkt = av_packet_alloc();
		while (true) {
			auto ret = av_read_frame(m_fmtCtx, pkt);
			if (ret < 0) {
				av_packet_free(&pkt);
				return nullptr;
			}

			if (pkt->stream_index == targetIndex) {
				return pkt;
			}
			else {
				av_packet_unref(pkt);
			}
		}

		return nullptr;
	}

}
