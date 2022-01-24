#ifndef DR_VIDEO_MEMORY_FRAME
#define DR_VIDEO_MEMORY_FRAME

#include "DRVideoFrame.h"

namespace drsdk {
	class DRVideoMemoryFrame : public DRVideoFrame
	{
	public:
		DRVideoMemoryFrame();
		~DRVideoMemoryFrame();

		virtual DRResult getImageBuffer(std::shared_ptr<DRImageBuffer>& buf) override;

		virtual int64_t getDecodeTime() override;

		virtual int64_t getPresentTime() override;
	private:

	private:

	};
}

#endif // !DR_VIDEO_MEMORY_FRAME
