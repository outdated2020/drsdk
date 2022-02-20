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

	struct DRAVPacket : AVPacket {

	};

	class DRBaseDemuxer
	{
	public:
		DRBaseDemuxer() {};
		virtual ~DRBaseDemuxer() {};

		virtual DRResult openMedia(const std::string& mediaPath, int64_t probeTime = 3000000) = 0;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) = 0;

		virtual DRResult getNextPacket(DRPacketType type, int streamIndex, std::shared_ptr<DRAVPacket> &packet) = 0;

		virtual DRResult getSeekPacket(DRPacketType type, int streamIndex, int64_t timeStamp, std::shared_ptr<DRAVPacket>& packet) = 0;
	};
}

#endif // !DRSDK_BASE_DEMUXER_H
