#ifndef DRSDK_BASE_DEMUXER_H
#define DRSDK_BASE_DEMUXER_H

#include "DRBasicDef.h"
#include "DRAVPacket.h"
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

	struct DRAVPacket : AVPacket {

	};

	class DRBaseDemuxer
	{
	public:
		DRBaseDemuxer() {};
		virtual ~DRBaseDemuxer() {};

		virtual DRResult open(const std::string& mediaPath, int64_t probeTime = 3000000) = 0;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) = 0;

		virtual DRResult getNextPacket(DRPacketType type, int streamIndex, std::shared_ptr<DRAVPacket> &packet) = 0;

		virtual DRResult getSeekPacket(DRPacketType type, int streamIndex, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<DRAVPacket>& packet) = 0;

		virtual DRResult addVideoInfo(int streamIndex, const DRVideoStreamInfo& videoInfo) {
			auto iter = m_mediaInfo.videoInfos.find(streamIndex);
			if (iter != m_mediaInfo.videoInfos.end()) {
				return DRR_STREAM_EXIST;
			}

			m_mediaInfo.videoInfos.insert(std::pair(streamIndex, videoInfo));
		};

		virtual DRResult addAudioInfo(int streamIndex, const DRAudioStreamInfo& audioInfo) {
			auto iter = m_mediaInfo.audoInfos.find(streamIndex);
			if (iter != m_mediaInfo.audoInfos.end()) {
				return DRR_STREAM_EXIST;
			}

			m_mediaInfo.audoInfos.insert(std::pair(streamIndex, audioInfo));
		};

	public:
		DRAVMediaInfo m_mediaInfo;
	};
}

#endif // !DRSDK_BASE_DEMUXER_H
