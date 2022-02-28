#include "DRFFmpegDemuxer.h"

namespace drsdk
{
	DRFFmpegDemuxer::DRFFmpegDemuxer()
	{
	}
	DRFFmpegDemuxer::~DRFFmpegDemuxer()
	{
		if (m_fmtctx) {
			avformat_close_input(&m_fmtctx);
		}
	}
	DRResult DRFFmpegDemuxer::open(const std::string& mediaPath, int64_t probeTime)
	{
		if (m_fmtctx) {
			avformat_close_input(&m_fmtctx);
			m_fmtctx = nullptr;
		}

		int ret = avformat_open_input(&m_fmtctx, mediaPath.c_str(), nullptr, nullptr);
		if (ret < 0) {
			return DRR_FILES_NO_EXIST;
		}

		m_fmtctx->max_analyze_duration = probeTime;
		ret = avformat_find_stream_info(m_fmtctx, nullptr);
		if (ret < 0) {
			return DRR_FAIL;
		}

		return DRR_OK;
	}
	DRResult DRFFmpegDemuxer::getMediaInfo(DRAVMediaInfo& mediaInfo)
	{
		return DRResult();
	}

	DRResult DRFFmpegDemuxer::getNextPacket(DRPacketType type, int streamIndex, std::shared_ptr<DRAVPacket>& packet)
	{

		return DRResult();
	}

	DRResult DRFFmpegDemuxer::getSeekPacket(DRPacketType type, int streamIndex, int64_t timeStamp, DRSeekPackerTpye seekType, std::shared_ptr<DRAVPacket>& packet)
	{
		return DRResult();
	}

}
