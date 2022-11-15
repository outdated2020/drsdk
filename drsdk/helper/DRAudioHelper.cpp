#include "DRAudioHelper.h"

namespace drsdk {
	DRAudioSampleFormat convertFromAVSampleFmt(AVSampleFormat fmt)
	{
		auto ret = DRAUDIO_SAMPLE_NONE;

		switch (fmt)
		{
		case AV_SAMPLE_FMT_NONE:
			break;
		case AV_SAMPLE_FMT_U8:
			ret = DRAUDIO_SAMPLE_U8;
			break;
		case AV_SAMPLE_FMT_S16:
			ret = DRAUDIO_SAMPLE_S16;
			break;
		case AV_SAMPLE_FMT_S32:
			ret = DRAUDIO_SAMPLE_S32;
			break;
		case AV_SAMPLE_FMT_FLT:
			ret = DRAUDIO_SAMPLE_FLT;
			break;
		case AV_SAMPLE_FMT_DBL:
			ret = DRAUDIO_SAMPLE_DBL;
			break;
		case AV_SAMPLE_FMT_U8P:
			ret = DRAUDIO_SAMPLE_U8P;
			break;
		case AV_SAMPLE_FMT_S16P:
			ret = DRAUDIO_SAMPLE_S16P;
			break;
		case AV_SAMPLE_FMT_S32P:
			ret = DRAUDIO_SAMPLE_S32P;
			break;
		case AV_SAMPLE_FMT_FLTP:
			ret = DRAUDIO_SAMPLE_FLTP;
			break;
		case AV_SAMPLE_FMT_DBLP:
			ret = DRAUDIO_SAMPLE_DBLP;
			break;
		case AV_SAMPLE_FMT_S64:
			ret = DRAUDIO_SAMPLE_S64;
			break;
		case AV_SAMPLE_FMT_S64P:
			ret = DRAUDIO_SAMPLE_S64P;
			break;
		case AV_SAMPLE_FMT_NB:
			break;
		default:
			break;
		}

		return ret;
	}

	AVSampleFormat convertFromDRAudioSampleFmt(DRAudioSampleFormat fmt)
	{
		auto sampleFmt = AV_SAMPLE_FMT_NONE;
		switch (fmt)
		{
		case drsdk::DRAUDIO_SAMPLE_NONE:
			break;
		case drsdk::DRAUDIO_SAMPLE_U8:
			sampleFmt = AV_SAMPLE_FMT_U8;
			break;
		case drsdk::DRAUDIO_SAMPLE_S16:
			sampleFmt = AV_SAMPLE_FMT_S16;
			break;
		case drsdk::DRAUDIO_SAMPLE_S32:
			sampleFmt = AV_SAMPLE_FMT_S32;
			break;
		case drsdk::DRAUDIO_SAMPLE_S64:
			sampleFmt = AV_SAMPLE_FMT_S64;
			break;
		case drsdk::DRAUDIO_SAMPLE_FLT:
			sampleFmt = AV_SAMPLE_FMT_FLT;
			break;
		case drsdk::DRAUDIO_SAMPLE_DBL:
			sampleFmt = AV_SAMPLE_FMT_DBL;
			break;
		case drsdk::DRAUDIO_SAMPLE_U8P:
			sampleFmt = AV_SAMPLE_FMT_U8P;
			break;
		case drsdk::DRAUDIO_SAMPLE_S16P:
			sampleFmt = AV_SAMPLE_FMT_S16P;
			break;
		case drsdk::DRAUDIO_SAMPLE_S32P:
			sampleFmt = AV_SAMPLE_FMT_S32P;
			break;
		case drsdk::DRAUDIO_SAMPLE_FLTP:
			sampleFmt = AV_SAMPLE_FMT_FLTP;
			break;
		case drsdk::DRAUDIO_SAMPLE_DBLP:
			sampleFmt = AV_SAMPLE_FMT_DBLP;
			break;
		case drsdk::DRAUDIO_SAMPLE_S64P:
			sampleFmt = AV_SAMPLE_FMT_S64P;
			break;
		default:
			break;
		}
		return sampleFmt;
	}

	int bytePerSample(DRAudioSampleFormat format)
	{
		int byteSize = 1;

		switch (format)
		{
		case drsdk::DRAUDIO_SAMPLE_NONE:
			break;
		case drsdk::DRAUDIO_SAMPLE_U8:
		case drsdk::DRAUDIO_SAMPLE_U8P:
			byteSize = 1;
			break;
		case drsdk::DRAUDIO_SAMPLE_S16:
		case drsdk::DRAUDIO_SAMPLE_S16P:
			byteSize = 2;
			break;
		case drsdk::DRAUDIO_SAMPLE_S32:
		case drsdk::DRAUDIO_SAMPLE_S32P:
			byteSize = 4;
			break;
		case drsdk::DRAUDIO_SAMPLE_S64:
		case drsdk::DRAUDIO_SAMPLE_S64P:
			byteSize = 8;
			break;
		case drsdk::DRAUDIO_SAMPLE_FLT:
		case drsdk::DRAUDIO_SAMPLE_FLTP:
			byteSize = 4;
			break;
		case drsdk::DRAUDIO_SAMPLE_DBL:
		case drsdk::DRAUDIO_SAMPLE_DBLP:
			byteSize = 8;
			break;
		default:
			break;
		}

		return byteSize;
	}
	bool AudioChannelPlanar(DRAudioSampleFormat format)
	{
		switch (format)
		{
		case drsdk::DRAUDIO_SAMPLE_NONE:
		case drsdk::DRAUDIO_SAMPLE_U8:
		case drsdk::DRAUDIO_SAMPLE_S16:
		case drsdk::DRAUDIO_SAMPLE_S32:
		case drsdk::DRAUDIO_SAMPLE_S64:
		case drsdk::DRAUDIO_SAMPLE_FLT:
		case drsdk::DRAUDIO_SAMPLE_DBL:
			return false;
		default:
			break;
		}
		return true;
	}
}