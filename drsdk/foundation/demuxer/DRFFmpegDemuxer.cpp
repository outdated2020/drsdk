#include "DRFFmpegDemuxer.h"
#include "DRMediaHelper.h"
#include "DRFFMpegPacket.h"
#include "DRLog.h"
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
		if (m_fmtCtx) {
			avformat_close_input(&m_fmtCtx);
		}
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
				info.pix_fmt = convertFromAVPixFmt(static_cast<AVPixelFormat>(stream->codecpar->format));
				if (stream->codecpar->color_space == AVColorSpace::AVCOL_SPC_BT709) {
					info.colorSpace = DRColorSpace::COLORSPACE_REC_709;
				}
				
				this->addVideoInfo(i, info);
			}
			else if (stream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO) {
				DRAudioStreamInfo info;
				info.codecId = convertFromAVCodecId(stream->codecpar->codec_id);
				info.channelNum = stream->codecpar->channels;
				info.bitRate = stream->codecpar->format;

				this->addAudioInfo(i, info);
			}
		}

		m_bHasVideo = m_mediaInfo.videoInfos.size() > 0;
		m_bHasAudio = m_mediaInfo.audoInfos.size() > 0;

		return DRR_OK;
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

	AVCodecParameters* DRFFmpegDemuxer::getDecodeParam(int streamIndex) const
	{
		if (m_fmtCtx) {
			return m_fmtCtx->streams[streamIndex]->codecpar;
		}

		return nullptr;
	}

	AVPacket* DRFFmpegDemuxer::getPacket(DRPacketType type)
	{
		if (!m_fmtCtx) {
			return nullptr;
		}

		auto getOnePacket = [this, type]() -> AVPacket* {
			AVPacket* ret = nullptr;
			switch (type)
			{
			case DRPacketType::DRPACKET_VIDEO:
				if (m_bHasVideo && m_vPktQueue.size()) {
					ret = m_vPktQueue.top();
					m_vPktQueue.pop();
				}
				break;
			case DRPacketType::DRPACKET_AUDIO:
				if (m_bHasAudio && m_aPktQueue.size()) {
					ret = m_aPktQueue.top();
					m_aPktQueue.pop();
				}
				break;
			default:
				break;
			}

			return ret;
		};

		AVPacket* pkt = getOnePacket();

		if (pkt) {
			return pkt;
		}

		//load more packet
		while (m_aPktQueue.size() <= 10 || m_vPktQueue.size() <= 10) {
			AVPacket* pkt = av_packet_alloc();
			auto ret = av_read_frame(m_fmtCtx, pkt);
			if (ret < 0) {
				av_packet_free(&pkt);
				return nullptr;
			}

			if (pkt->stream_index == m_targetVideoIndex) {
				m_vPktQueue.push(pkt);
			}
			else if (pkt->stream_index == m_targetAudioIndex) {
				m_aPktQueue.push(pkt);
			}
			else {
				av_packet_unref(pkt);
				av_packet_free(&pkt);
			}
		}

		pkt = getOnePacket();

		if (pkt) {
			return pkt;
		}
	}

}
