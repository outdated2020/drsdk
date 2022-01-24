#ifndef DR_VIDEO_FRAME
#define DR_VIDEO_FRAME

extern "C" {
#include "libavcodec/avcodec.h"
}

#include <memory>
#include "DRBasicDef.h"

namespace drsdk {

	struct DRImageBuffer : AVFrame{
		void* deviceHandle;
	};

	class DRVideoFrame
	{
	public:
		DRVideoFrame() {};
		virtual ~DRVideoFrame() {};

		virtual DRResult getImageBuffer(std::shared_ptr<DRImageBuffer>& buf) = 0;

		virtual int64_t getDecodeTime() = 0;

		virtual int64_t getPresentTime() = 0;
	private:

	};
}

#endif // !DR_VIDEO_FRAME
