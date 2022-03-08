#ifndef DRSDK_FFMPEG_PACKET_H
#define DRSDK_FFMPEG_PACKET_H

#include "DRBasePacket.h"
extern "C"
{
#include "libavformat/avformat.h"
}

namespace drsdk
{
	class DRFFMpegPacket : public IDRBasePacket
	{
	public:
		DRFFMpegPacket(std::shared_ptr<IDRBaseDemuxer> demuxer, AVPacket* pkt = nullptr) : IDRBasePacket(demuxer){
			m_pFFPkt = av_packet_alloc();
			if (pkt) {
				av_packet_move_ref(m_pFFPkt, pkt);
			}
		}

		~DRFFMpegPacket() {
			if (m_pFFPkt) {
				av_packet_unref(m_pFFPkt);
				av_packet_free(&m_pFFPkt);
			}
		};

		virtual int64_t pts() const override
		{
			if (m_pFFPkt) {
				return m_pFFPkt->pts;
			} 
			else {
				return -1;
			}
		}

		virtual int64_t dts() const override
		{
			if (m_pFFPkt) {
				return m_pFFPkt->dts;
			}
			else {
				return -1;
			}
		}

		virtual DRResult getData(DRPacketData& data) override
		{
			if (!m_pFFPkt) {
				return DRR_PACKET_NO_EXIST;
			}

			data = DRPacketData(m_pFFPkt->data, m_pFFPkt->size);

			return DRR_OK;
		}

		virtual DRResult refFFPkt(AVPacket* pkt) {
			if (!pkt || !m_pFFPkt) {
				return DRR_NULLPTR;
			}

			av_packet_unref(m_pFFPkt);
			av_packet_ref(m_pFFPkt, pkt);

			return DRR_OK;
		}

		virtual AVPacket* getOriginAVPacketAddr() const {
			return m_pFFPkt;
		}


		virtual int streamIndex() const override
		{
			if (m_pFFPkt) {
				return m_pFFPkt->stream_index;
			}

			return -1;
		}


		virtual bool isKeyFrame() override
		{
			return m_pFFPkt->flags | AV_PKT_FLAG_KEY;
		}

	private:
		AVPacket* m_pFFPkt = nullptr;
	};
}

#endif // DRSDK_FFMPEG_PACKET_H