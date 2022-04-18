#ifndef DRSDK_FFMPEGDEMUXER_H
#define DRSDK_FFMPEGDEMUXER_H

#include <queue>

#include "DRMediaInfoDef.h"
#include "DRBaseDemuxer.h"
#include "DRFFMpegPacket.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace drsdk {
	class AVPacketCmp
	{
	public:
		bool operator()(AVPacket* a, AVPacket* b) {
			return a->dts > b->dts;
		}
	};

	class DRFFmpegDemuxer : public IDRBaseDemuxer
	{
	public:
		DRFFmpegDemuxer();
		~DRFFmpegDemuxer();

		// Í¨¹ý DRBaseDemuxer ¼Ì³Ð
		virtual DRResult open(const std::string& url, int64_t probeTime = 3000000) override;

		virtual DRResult getMediaInfo(DRAVMediaInfo& mediaInfo) const override;

		virtual DRResult getNextPacket(DRPacketType type, std::shared_ptr<IDRBasePacket>& packet) override;

		virtual DRResult getSeekPacket(DRPacketType type, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<IDRBasePacket>& packet) override;

		virtual AVCodecParameters* getDecodeParam(int streamIndex) const override;

	private:
		AVPacket* getPacket(DRPacketType type);

	private:
		AVFormatContext* m_fmtCtx = nullptr;

		std::priority_queue<AVPacket*, std::vector<AVPacket*>, AVPacketCmp> m_vPktQueue;
		std::priority_queue<AVPacket*, std::vector<AVPacket*>, AVPacketCmp> m_aPktQueue;
	};
}

#endif // !DRSDK_FFMPEGDEMUXER_H
