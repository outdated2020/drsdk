#include "DRFFmpegVideoFrame.h"

namespace drsdk
{
	DRFFmpegVideoFrame::DRFFmpegVideoFrame()
	{
		m_FFmpegFrame = av_frame_alloc();
	}
	DRFFmpegVideoFrame::~DRFFmpegVideoFrame()
	{
		if (m_FFmpegFrame) {
			av_frame_unref(m_FFmpegFrame);
			av_frame_free(&m_FFmpegFrame);
			m_FFmpegFrame = nullptr;
		}
	}
	DRResult DRFFmpegVideoFrame::getImageBuffer(DRImageBuffer& buf)
	{
		return DRResult();
	}

	int64_t DRFFmpegVideoFrame::getDecodeTime()
	{
		return int64_t();
	}

	int64_t DRFFmpegVideoFrame::getPresentTime()
	{
		return int64_t();
	}

	DRPixelFormat DRFFmpegVideoFrame::getPixelFormat() const
	{
		return DRPixelFormat();
	}

	DRResult DRFFmpegVideoFrame::downLinkToMemory(std::shared_ptr<IDRVideoFrame>& frame)
	{
		return DRResult();
	}

	DRResult DRFFmpegVideoFrame::refFFmpegFrmae(AVFrame* frame)
	{
		if (m_FFmpegFrame) {
			av_frame_unref(m_FFmpegFrame);
			av_frame_move_ref(frame, m_FFmpegFrame);
		}
		return DRResult();
	}
}
