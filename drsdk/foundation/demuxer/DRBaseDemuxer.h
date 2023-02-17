#ifndef DRSDK_BASE_DEMUXER_H
#define DRSDK_BASE_DEMUXER_H

#include "DRBasicDef.h"
#include "DRMediaInfoDef.h"
#include "DRBasePacket.h"
#include <memory>
#include <mutex>

namespace drsdk
{
	enum class DRPacketType {
		DRPACKET_VIDEO,
		DRPACKET_AUDIO,
	};

	enum class DRSeekPackerTpye {
		DRSEEK_PACKET_IDR,
		DRSEEK_PACKET_NORMAL,
	};

	class IDRBaseDemuxer : virtual public std::enable_shared_from_this<IDRBaseDemuxer>
	{
	public:
		IDRBaseDemuxer() {};

		virtual ~IDRBaseDemuxer() {};

		virtual DRResult open(const std::string& url, int64_t probeTime = 3000000) = 0;

		virtual void close() = 0;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) const = 0;

		virtual DRResult chooseVideoStreamIndex(int videoIndex = 0) {
			m_targetVideoIndex = videoIndex;
			return DRR_OK;
		}

		virtual DRResult chooseAudioStreamIndex(int audioIndex = 1) {
			m_targetAudioIndex = audioIndex;
			return DRR_OK;
		}

		virtual DRResult getNextPacket(DRPacketType type, std::shared_ptr<IDRBasePacket> &packet) = 0;

		virtual DRResult getSeekPacket(DRPacketType type, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet) = 0;

		virtual DRResult addVideoInfo(int streamIndex, const DRVideoStreamInfo& videoInfo) {
			auto iter = m_mediaInfo.videoInfos.find(streamIndex);
			if (iter != m_mediaInfo.videoInfos.end()) {
				return DRR_INVALID_PARAM;
			}

			m_mediaInfo.videoInfos.insert(std::pair(streamIndex, videoInfo));

			return DRR_OK;
		};

		virtual DRResult addAudioInfo(int streamIndex, const DRAudioStreamInfo& audioInfo) {
			auto iter = m_mediaInfo.audoInfos.find(streamIndex);
			if (iter != m_mediaInfo.audoInfos.end()) {
				return DRR_INVALID_PARAM;
			}

			m_mediaInfo.audoInfos.insert(std::pair(streamIndex, audioInfo));

			return DRR_OK;
		};

		std::string getUrl() const {
			return m_mediaInfo.url;
		}

		DRBasicStreamInfo* getStreamInfo(int streamIndex) {
			auto videoIter = m_mediaInfo.videoInfos.find(streamIndex);
			if (videoIter != m_mediaInfo.videoInfos.end()) {
				return &videoIter->second;
			}

			auto audioIter = m_mediaInfo.audoInfos.find(streamIndex);
			if (audioIter != m_mediaInfo.audoInfos.end()) {
				return &audioIter->second;
			}

			return nullptr;
		}

		virtual AVCodecParameters* getDecodeParam(DRMediaType type) const = 0;

		virtual DRRational convertToDRTimeBase(int streamIndex, int64_t time) = 0;

	public:
		DRAVMediaInfo m_mediaInfo;
		int m_targetVideoIndex = -1;
		int m_targetAudioIndex = -1;
		std::mutex m_mtx;
		bool m_bHasVideo = false;
		bool m_bHasAudio = false;
	};
}

#endif // !DRSDK_BASE_DEMUXER_H
