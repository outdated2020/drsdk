#ifndef DRSDK_FFMPEGDEMUXER_H
#define DRSDK_FFMPEGDEMUXER_H

#include "DRMediaInfoDef.h"
#include "DRBaseDemuxer.h"
#include "DRBasePacket.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace drsdk {
	class DRFFmpegDemuxer : public DRBaseDemuxer
	{
	public:
		DRFFmpegDemuxer();
		~DRFFmpegDemuxer();

		// Í¨¹ý DRBaseDemuxer ¼Ì³Ð
		virtual DRResult open(const std::string& mediaPath, int64_t probeTime = 3000000) override;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) override;

		virtual DRResult getNextPacket(DRPacketType type, int streamIndex, std::shared_ptr<IDRBasePacket>& packet) override;

		virtual DRResult getSeekPacket(DRPacketType type, int streamIndex, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet) override;

	private:

	private:
		AVFormatContext* m_fmtCtx = nullptr;
	};
}

#endif // !DRSDK_FFMPEGDEMUXER_H
