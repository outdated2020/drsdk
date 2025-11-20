#include "DRAudioSampleAllocator.h"
#include "DRAudioHelper.h"
#include "DRFFMpegAudioSample.h"

namespace drsdk {
	std::shared_ptr<IDRAudioSample> DRAudioSampleAllocator::allocAudioSampleBuffer(DRAudioSampleFormat format, int channelNum, int sampleRate, int sampleNum, uint8_t* buffer)
	{
		AVFrame* audioFrame = av_frame_alloc();
		audioFrame->sample_rate = sampleRate;
		audioFrame->nb_samples = sampleNum;
		audioFrame->format = static_cast<int>(convertFromDRAudioSampleFmt(format));
		
		bool isPlanar = AudioChannelPlanar(format);

		if (isPlanar) {
			for (int i = 0; i < channelNum; ++i) {
				audioFrame->linesize[i] = sampleNum * bytePerSample(format);
			}
		}
		else {
			audioFrame->linesize[0] = sampleNum * channelNum * bytePerSample(format);
		}
		audioFrame->ch_layout.nb_channels = channelNum;
		audioFrame->ch_layout.order = AV_CHANNEL_ORDER_NATIVE;
		audioFrame->ch_layout.u.mask = 3;

		auto ret = av_frame_get_buffer(audioFrame, 32);

		auto drSample = std::make_shared<DRFFMpegAudioSamples>();
		drSample->refFFMpegSample(audioFrame);

		return drSample;
	}

	DRResult DRAudioSampleAllocator::deallocAudioSample(IDRAudioSample* sample)
	{
		return DRR_OK;
	}
}
