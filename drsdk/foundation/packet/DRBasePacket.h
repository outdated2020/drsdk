#ifndef DRSDK_BASE_PACKET
#define DRSDK_BASE_PACKET

namespace drsdk
{
	struct DRPacketData 
	{
		uint8_t* data = nullptr;
		int64_t size = 0;
	};

	class IDRBasePacket
	{
	public:
		IDRBasePacket() {};
		virtual ~IDRBasePacket() {};

		virtual int64_t pts() const = 0;

		virtual int64_t dts() const = 0;

		virtual DRResult getData(DRPacketData& data) = 0;
	};
}

#endif // DRSDK_BASE_PACKET