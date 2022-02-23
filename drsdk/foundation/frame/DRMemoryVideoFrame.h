#ifndef DR_VIDEO_MEMORY_FRAME
#define DR_VIDEO_MEMORY_FRAME

#include "DRBaseVideoFrame.h"

namespace drsdk {
	class DRVideoMemoryFrame : public IDRVideoFrame
	{
	public:
		DRVideoMemoryFrame();
		~DRVideoMemoryFrame();

		virtual DRResult getImageBuffer(DRImageBuffer& buf) override;

		virtual int64_t getDecodeTime() override;

		virtual int64_t getPresentTime() override;
	private:
		DRImageBuffer m_imageBuffer;
	};
}

#endif // !DR_VIDEO_MEMORY_FRAME
