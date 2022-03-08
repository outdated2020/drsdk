#ifndef DRSDK_BASE_PACKET
#define DRSDK_BASE_PACKET

#include "DRMediaInfoDef.h"

#include <memory>

namespace drsdk
{
	struct DRPacketData 
	{
		uint8_t* data = nullptr;
		int64_t size = 0;
		DRPacketData(uint8_t* data_, int64_t size_) {
			data = data_;
			size = size_;
		}
	};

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

		virtual DRResult getData(DRPacketData& data) = 0;

		virtual bool isKeyFrame() = 0;

		virtual std::shared_ptr<IDRBaseDemuxer> getDemuxer() const {
			return m_pDemuxer;
		}

	private:
		std::shared_ptr<IDRBaseDemuxer> m_pDemuxer = nullptr;
	};

}

#endif // DRSDK_BASE_PACKET