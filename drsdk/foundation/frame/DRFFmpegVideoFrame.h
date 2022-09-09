#ifndef DRSDK_FFMPEG_VIDEO_FRAME_H
#define DRSDK_FFMPEG_VIDEO_FRAME_H

#include "DRBaseVideoFrame.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace drsdk 
{
	struct DRFFmpegVideoFrameParam : DRVideoFrameParam
	{

	};

	class DRFFmpegVideoFrame : public IDRVideoFrame 
	{
	public:
		DRFFmpegVideoFrame(const DRFFmpegVideoFrameParam *param);

		virtual ~DRFFmpegVideoFrame();


		// Í¨¹ý IDRVideoFrame ¼Ì³Ð
		virtual DRResult getImageBuffer(DRImageBuffer& buf) override;

		virtual int64_t getDecodeTime() override;

		virtual int64_t getPresentTime() override;

		virtual DRPixelFormat getPixelFormat() const override;

		virtual DRResult uploadHostMemoryToTexture(uint8_t* data) override;

		virtual DRResult downLinkToMemory(std::shared_ptr<IDRVideoFrame> &pFrame) override;

		virtual DRResult refFFmpegFrame(AVFrame* pFrame);

		virtual AVFrame* getAVFrame();

	private:
		AVFrame* m_FFmpegFrame = nullptr;

	};
}

#endif // !DRSDK_FFMPEG_VIDEO_FRAME_H
