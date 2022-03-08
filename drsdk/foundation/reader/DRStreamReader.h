#ifndef DRSDK_STREAM_READER_H
#define DRSDK_STREAM_READER_H

#include "DRBasicDef.h"
#include "DRBaseVideoReader.h"
#include "DRBaseDemuxer.h"
#include "DRBaseVideoDecoder.h"

#include <string>
#include <memory>

namespace drsdk
{
	class DRStreamReader : public IDRBaseVideoReader
	{
	public:
		DRStreamReader();

		~DRStreamReader();

		virtual DRResult open(const std::string& url) override;

		virtual DRResult getNextFrame(std::shared_ptr<IDRVideoFrame>& frame) override;

		virtual DRResult getSeekFrame(int64_t timestamp, std::shared_ptr<IDRVideoFrame>& frame) override;

	private:
		virtual std::shared_ptr<IDRVideoFrame> decodeOneFrame(const std::shared_ptr<IDRBasePacket> &packet);

	private:
		std::shared_ptr<IDRBaseDemuxer> m_pDemuxer = nullptr;
		std::shared_ptr<IDRBaseVideoDecoder> m_pDecoder = nullptr;
	};
}

#endif // DRSDK_STREAM_READER_H