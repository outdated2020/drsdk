#ifndef DRSDK_BASE_DEMUXER_H
#define DRSDK_BASE_DEMUXER_H

#include "DRBasicDef.h"
#include "DRMediaInfoDef.h"
#include "DRBasePacket.h"
#include <memory>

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

	class DRBaseDemuxer
	{
	public:
		DRBaseDemuxer() {};
		virtual ~DRBaseDemuxer() {};

		virtual DRResult open(const std::string& mediaPath, int64_t probeTime = 3000000) = 0;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) const = 0;

		virtual DRResult setTargetStreamIndex(int videoIndex = 0, int audioIndex = 1) {
			m_targetVideoIndex = videoIndex;
			m_targetAudioIndex = audioIndex;

			return DRR_OK;
		}

		virtual DRResult getNextPacket(DRPacketType type, std::shared_ptr<IDRBasePacket> &packet) = 0;

		virtual DRResult getSeekPacket(DRPacketType type, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet) = 0;

		virtual DRResult addVideoInfo(int streamIndex, const DRVideoStreamInfo& videoInfo) {
			auto iter = m_mediaInfo.videoInfos.find(streamIndex);
			if (iter != m_mediaInfo.videoInfos.end()) {
				return DRR_STREAM_EXIST;
			}

			m_mediaInfo.videoInfos.insert(std::pair(streamIndex, videoInfo));

			return DRR_OK;
		};

		virtual DRResult addAudioInfo(int streamIndex, const DRAudioStreamInfo& audioInfo) {
			auto iter = m_mediaInfo.audoInfos.find(streamIndex);
			if (iter != m_mediaInfo.audoInfos.end()) {
				return DRR_STREAM_EXIST;
			}

			m_mediaInfo.audoInfos.insert(std::pair(streamIndex, audioInfo));

			return DRR_OK;
		};

	public:
		DRAVMediaInfo m_mediaInfo;
		int m_targetVideoIndex = 0;
		int m_targetAudioIndex = 1;
	};
}

#endif // !DRSDK_BASE_DEMUXER_H
