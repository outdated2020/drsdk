#include "DRFFmpegVideoFrame.h"

namespace drsdk
{
	DRFFmpegVideoFrame::DRFFmpegVideoFrame(const DRFFmpegVideoFrameParam *param) : IDRVideoFrame(param)
	{
		m_FFmpegFrame = av_frame_alloc();
	}
	DRFFmpegVideoFrame::~DRFFmpegVideoFrame()
	{
		if (m_FFmpegFrame) {
			av_frame_unref(m_FFmpegFrame);
			av_frame_free(&m_FFmpegFrame);
		}
	}
	DRResult DRFFmpegVideoFrame::getImageBuffer(DRImageBuffer& buf)
	{
		buf.data[0] = m_FFmpegFrame->data[0];
		buf.data[1] = m_FFmpegFrame->data[1];
		buf.data[2] = m_FFmpegFrame->data[2];
		buf.pitch[0] = m_FFmpegFrame->linesize[0];
		buf.pitch[1] = m_FFmpegFrame->linesize[1];
		buf.pitch[2] = m_FFmpegFrame->linesize[2];

		return DRR_OK;
	}

	int64_t DRFFmpegVideoFrame::getDecodeTime()
	{
		return int64_t();
	}

	int64_t DRFFmpegVideoFrame::getPresentTime()
	{
		return m_FFmpegFrame->pts;
	}

	DRPixelFormat DRFFmpegVideoFrame::getPixelFormat() const
	{
		return m_pixFmt;
	}

	DRResult DRFFmpegVideoFrame::uploadHostMemoryToTexture(uint8_t* data)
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

	AVFrame* DRFFmpegVideoFrame::getAVFrame()
	{
		return m_FFmpegFrame;
	}

	//int64_t DRFFmpegVideoFrame::getMediaTime() const
	//{
	//	return m_FFmpegFrame->pts;
	//}

}
