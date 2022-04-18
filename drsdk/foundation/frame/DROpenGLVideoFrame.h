#ifndef DRSDK_OPENGL_VIDEO_FRAME_H
#define DRSDK_OPENGL_VIDEO_FRAME_H

#include "DRBaseVideoFrame.h"

namespace drsdk
{
	struct DROpenGLVideoFrameParam : DRVideoFrameParam
	{
		unsigned int texId;
	};

	class DROpenGLVideoFrame : public IDRVideoFrame
	{
	public:
		DROpenGLVideoFrame(const DROpenGLVideoFrameParam* param);

		~DROpenGLVideoFrame();

		virtual DRResult getImageBuffer(DRImageBuffer& buf) override;

		virtual int64_t getDecodeTime() override;

		virtual int64_t getPresentTime() override;

		virtual DRPixelFormat getPixelFormat() const override;

		void setTextureId(unsigned int texId) {
			m_textureId = texId;
		}

		unsigned int getTextureId() const {
			return m_textureId;
		}

		virtual DRResult downLinkToMemory(std::shared_ptr<IDRVideoFrame>& pFrame) override;

		virtual DRResult uploadHostMemoryToTexture(uint8_t* data) override;

	private:
		unsigned int m_textureId = -1;

	};
}

#endif //DRSDK_OPENGL_VIDEO_FRAME_H
