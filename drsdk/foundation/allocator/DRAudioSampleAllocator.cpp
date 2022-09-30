#include "DRAudioSampleAllocator.h"
#include "DRAudioHelper.h"
#include "DRFFMpegAudioSample.h"

namespace drsdk {
	std::shared_ptr<IDRAudioSample> DRAudioSampleAllocator::allocAudioSampleBuffer(DRAudioSampleFormat format, int channelNum, int sampleRate, int sampleNum, uint8_t* buffer)
	{
		AVFrame* audioFrame = av_frame_alloc();
		audioFrame->channels = channelNum;
		audioFrame->sample_rate = sampleRate;
		audioFrame->nb_samples = sampleNum;
		audioFrame->format = static_cast<int>(convertFromDRAudioSampleFmt(format));
		auto size = sampleNum * channelNum * bytePerSample(format);
		audioFrame->linesize[0] = sampleNum * channelNum * bytePerSample(format);
		audioFrame->channel_layout = AV_CH_LAYOUT_STEREO;

		auto ret = av_frame_get_buffer(audioFrame, 4);

		auto drSample = std::make_shared<DRFFMpegAudioSamples>();
		drSample->refFFMpegSample(audioFrame);

		return drSample;
	}

	DRResult DRAudioSampleAllocator::deallocAudioSample(IDRAudioSample* sample)
	{
		return DRR_OK;
	}
}
