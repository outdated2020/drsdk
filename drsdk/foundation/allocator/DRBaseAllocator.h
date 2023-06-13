#ifndef DRSDK_BASE_ALLOCATER_H
#define DRSDK_BASE_ALLOCATER_H

#include <vector>
#include <memory>
#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include "DRBaseVideoFrameDef.h"

namespace drsdk
{

	class IDRVideoFrame;
	class IDRBaseAllocater : public std::enable_shared_from_this<IDRBaseAllocater>
	{
	public:
		IDRBaseAllocater() {};
		virtual ~IDRBaseAllocater() {};

		virtual std::shared_ptr<IDRVideoFrame> allocVideoFrameBuffer(DRPixelFormat pixfmt, DRSizei size, const uint8_t *buffer) = 0;

		virtual DRResult deallocVideoFrameBuffer(IDRVideoFrame *frame) = 0;

		virtual DRResult clearVideoFrames() = 0;

	private:
		std::vector<std::shared_ptr<IDRVideoFrame>> m_unusedBuffer;
	};
}

#endif // !DRSDK_BASE_ALLOCATER_H