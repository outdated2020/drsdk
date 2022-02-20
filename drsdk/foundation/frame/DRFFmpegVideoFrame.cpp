#include "DRFFmpegVideoFrame.h"

namespace drsdk
{
	DRFFmpegVideoFrame::DRFFmpegVideoFrame()
	{
		m_FFmpegFrame = av_frame_alloc();
	}
	DRFFmpegVideoFrame::~DRFFmpegVideoFrame()
	{
		av_frame_free(&m_FFmpegFrame);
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

	DRResult DRFFmpegVideoFrame::downLinkToMemory(std::shared_ptr<IDRVideoFrame> &pFrame)
	{
		return DRResult();
	}

	DRResult DRFFmpegVideoFrame::refFFmpegFrame(AVFrame* pFrame)
	{
		if(pFrame)
		{
			av_frame_unref(m_FFmpegFrame);
			av_frame_move_ref(m_FFmpegFrame, pFrame);
			return DRResult::DRR_OK;
		}
		return DRResult::DRR_FAIL;
	}
}
