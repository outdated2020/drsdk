#ifndef DRSDK_AUDIO_SAMPLE_H
#define DRSDK_AUDIO_SAMPLE_H

#include "DRBasicDef.h"

namespace drsdk
{
	struct DRAudioSampleData {
		DRCodecId codecId = DRCODEC_AUDIO_NONE;
		int nChannel = 0;
		int size[8] = { 0 };
		uint8_t* data[8] = { 0 };

	};

	class IDRAudioSample
	{
	public:
		IDRAudioSample() {};
		virtual ~IDRAudioSample() {};

		virtual DRResult getSampleData(DRAudioSampleData& data) = 0;

		virtual int64_t getDecodeTime() = 0;

		virtual int64_t getPresentTime() = 0;
	};
}

#endif //DRSDK_AUDIO_SAMPLE_H