#ifndef DRSDK_AUDIO_SAMPLE_ALLOCATOR
#define DRSDK_AUDIO_SAMPLE_ALLOCATOR

#include "DRBaseSampleAllocator.h"
#include <memory>

namespace drsdk
{
	class DRAudioSampleAllocator : public IDRBaseSampleAllocator
	{
	public:
		std::shared_ptr<IDRAudioSample> allocAudioSampleBuffer(DRAudioSampleFormat format, int channelNum, int sampleRate, int sampleNum, int sampleLayout, uint8_t* buffer) override;


		DRResult deallocAudioSample(IDRAudioSample* sample) override;

	};
}

#endif //DRSDK_AUDIO_SAMPLE_ALLOCATOR