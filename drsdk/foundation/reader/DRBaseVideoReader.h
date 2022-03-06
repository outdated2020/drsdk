#ifndef DRSDK_BASE_READER_H
#define DRSDK_BASE_READER_H

#include "DRBasicDef.h"
#include "DRBaseVideoFrame.h"

#include <string>

namespace drsdk
{
	class IDRBaseVideoReader
	{
	public:
		IDRBaseVideoReader() {};
		virtual ~IDRBaseVideoReader() {};

		virtual DRResult open(const std::string& url) = 0;

		virtual DRResult getNextFrame(std::shared_ptr<IDRVideoFrame>& frame) = 0;

		virtual DRResult getSeekFrame(int64_t timestamp, std::shared_ptr<IDRVideoFrame>& frame) = 0;
	};
}

#endif // DRSDK_BASE_READER_H