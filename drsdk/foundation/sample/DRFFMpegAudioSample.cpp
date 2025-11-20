#include "DRFFMpegAudioSample.h"
#include "DRAudioHelper.h"
#include "DRUtils.h"

namespace drsdk
{
	DRFFMpegAudioSamples::DRFFMpegAudioSamples()
	{
		m_pFFmpegFrame = av_frame_alloc();
	}

	DRFFMpegAudioSamples::DRFFMpegAudioSamples(const AudioSampleParam& param)
	{
		this->init(param);
	}

	DRFFMpegAudioSamples::~DRFFMpegAudioSamples()
	{
		if (m_pFFmpegFrame) {
			av_frame_unref(m_pFFmpegFrame);
			av_frame_free(&m_pFFmpegFrame);
			m_pFFmpegFrame = nullptr;
		}
	}

	DRResult DRFFMpegAudioSamples::getSampleData(DRAudioSampleData& data)
	{
		data.reset();

		RETURN_IF_NULL(m_pFFmpegFrame, DRR_INVALID_STATE);

		for (auto plane = 0; plane < m_pFFmpegFrame->ch_layout.nb_channels; ++plane) {
			data.data[plane] = m_pFFmpegFrame->data[plane];
			data.planeSize[plane] = m_pFFmpegFrame->linesize[plane];
		}

		return DRR_OK;
	}

	int64_t DRFFMpegAudioSamples::getMediaTime() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, -1);

		return m_pFFmpegFrame->pts;
	}

	DRAudioSampleFormat DRFFMpegAudioSamples::getSampleFormat() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, DRAUDIO_SAMPLE_NONE);

		return convertFromAVSampleFmt(static_cast<AVSampleFormat>(m_pFFmpegFrame->format));
	}

	int DRFFMpegAudioSamples::getSampleChannel() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, -1);

		return m_pFFmpegFrame->ch_layout.nb_channels;
	}

	int DRFFMpegAudioSamples::getLayout() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, -1);

		return m_pFFmpegFrame->ch_layout.order;
	}

	int64_t DRFFMpegAudioSamples::getSampleNum() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, -1);

		return m_pFFmpegFrame->nb_samples;
	}

	void DRFFMpegAudioSamples::refFFMpegSample(AVFrame* ffSample)
	{
		if (m_pFFmpegFrame) {
			av_frame_unref(m_pFFmpegFrame);
		}

		av_frame_move_ref(m_pFFmpegFrame, ffSample);

		
	}
	int DRFFMpegAudioSamples::getSampleRate() const
	{
		RETURN_IF_NULL(m_pFFmpegFrame, -1);

		return m_pFFmpegFrame->sample_rate;
	}
}