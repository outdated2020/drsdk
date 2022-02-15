#ifndef DRSDK_BASE_ALLOCATER_H
#define DRSDK_BASE_ALLOCATER_H

#include <vector>
#include <memory>
#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"

namespace drsdk
{

	class IDRVideoFrame;
	class IDRBaseAllocater
	{
	public:
		IDRBaseAllocater() {};
		virtual ~IDRBaseAllocater() = 0;

		virtual DRResult allocVideoFrameBuffer(DRPixelFormat pixfmt, DRSizei size, std::shared_ptr<IDRVideoFrame> &frame) = 0;

	private:
		std::vector<std::shared_ptr<IDRVideoFrame>> m_unusedBuffer;
	};
}

#endif // !DRSDK_BASE_ALLOCATER_H
