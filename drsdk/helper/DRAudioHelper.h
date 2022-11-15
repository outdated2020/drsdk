#ifndef DRSDK_AUDIO_HELPER
#define DRSDK_AUDIO_HELPER

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
extern "C"
{
#include "libavutil/samplefmt.h"
}

namespace drsdk{
	DRAudioSampleFormat convertFromAVSampleFmt(AVSampleFormat fmt);

	AVSampleFormat convertFromDRAudioSampleFmt(DRAudioSampleFormat fmt);

	int bytePerSample(DRAudioSampleFormat);

	bool AudioChannelPlanar(DRAudioSampleFormat format);
}

#endif //DRSDK_AUDIO_HELPER