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

	int getByteByAudioFormat(DRAudioSampleFormat format)
	{
		return 0;
	}
}