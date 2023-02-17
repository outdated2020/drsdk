#ifndef DRSDK_BASE_PACKET
#define DRSDK_BASE_PACKET

#include "DRMediaInfoDef.h"
extern "C"
{
#include "libavformat/avformat.h"
}

#include <memory>
#include <any>

namespace drsdk
{

	class IDRBaseDemuxer;
	class IDRBasePacket
	{
	public:
		IDRBasePacket(std::shared_ptr<IDRBaseDemuxer> demuxer) {
			m_pDemuxer = demuxer;
		};
		virtual ~IDRBasePacket() {};

		virtual int64_t pts() const = 0;

		virtual int64_t dts() const = 0;

		virtual int streamIndex() const = 0;

		virtual bool isKeyFrame() = 0;

		virtual std::shared_ptr<IDRBaseDemuxer> getDemuxer() const {
			return m_pDemuxer.lock();
		}

		virtual AVPacket* getAVPacket() const = 0;

	private:
		std::weak_ptr<IDRBaseDemuxer> m_pDemuxer;
	};

}

#endif // DRSDK_BASE_PACKET