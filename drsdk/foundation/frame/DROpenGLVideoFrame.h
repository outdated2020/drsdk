#ifndef DRSDK_OPENGL_VIDEO_FRAME_H
#define DRSDK_OPENGL_VIDEO_FRAME_H

#include "DRBaseVideoFrame.h"

namespace drsdk
{
	class DROpenGLVideoFrame : public IDRVideoFrame
	{
	public:
		DROpenGLVideoFrame();

		~DROpenGLVideoFrame();

	public:
		virtual DRResult getImageBuffer(DRImageBuffer& buf) override;


		virtual int64_t getDecodeTime() override;


		virtual int64_t getPresentTime() override;


		virtual DRPixelFormat getPixelFormat() const override;


		virtual DRResult downLinkToMemory(std::shared_ptr<IDRVideoFrame>& pFrame) override;

	};
}

#endif //DRSDK_OPENGL_VIDEO_FRAME_H
