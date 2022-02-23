#ifndef DRSDK_FFMPEG_VIDEO_FRAME_H
#define DRSDK_FFMPEG_VIDEO_FRAME_H

#include "DRBaseVideoFrame.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace drsdk 
{
	class DRFFmpegVideoFrame : public IDRVideoFrame 
	{
	public:
		DRFFmpegVideoFrame();
		virtual ~DRFFmpegVideoFrame();


		// Í¨¹ý IDRVideoFrame ¼Ì³Ð
		virtual DRResult getImageBuffer(DRImageBuffer& buf) override;

		virtual int64_t getDecodeTime() override;

		virtual int64_t getPresentTime() override;

		virtual DRPixelFormat getPixelFormat() const override;

		virtual DRResult downLinkToMemory(std::shared_ptr<IDRVideoFrame> &pFrame) override;

		virtual DRResult refFFmpegFrame(AVFrame* pFrame);

	private:
		AVFrame* m_FFmpegFrame = nullptr;

	};
}

#endif // !DRSDK_FFMPEG_VIDEO_FRAME_H
