#ifndef DRSDK_BASE_SAMPLE_ALLOCATOR
#define DRSDK_BASE_SAMPLE_ALLOCATOR

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include <memory>

namespace drsdk {

	class IDRAudioSample;
	class IDRBaseSampleAllocator {
	public:
		IDRBaseSampleAllocator() {};
		virtual ~IDRBaseSampleAllocator() {};

		virtual std::shared_ptr<IDRAudioSample> allocAudioSampleBuffer(DRAudioSampleFormat format, int channelNum, int sampleRate, int sampleNum, int sampleLayout, uint8_t* buffer) = 0;

		virtual DRResult deallocAudioSample(IDRAudioSample* sample) = 0;
	};
}

#endif //DRSDK_BASE_SAMPLE_ALLOCATOR