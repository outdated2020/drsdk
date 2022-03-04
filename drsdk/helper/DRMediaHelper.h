#ifndef DRSDK_MEDIA_HELPER_H
#define DRSDK_MEDIA_HELPER_H

#include "DRBasicDef.h"
extern "C"
{
#include "libavformat/avformat.h"
}

namespace drsdk
{
	DRPixelFormat convertFromAVPixFmt(AVPixelFormat fmt) {
		auto ret = DRPixelFormat::DRPIXFMT_NONE;
		switch (fmt)
		{
		case AV_PIX_FMT_YUV420P:
			ret = DRPIXFMT_YUV420P;
			break;
		case AV_PIX_FMT_RGBA:
			ret = DRPIXFMT_RGBA;
			break;
		case AV_PIX_FMT_RGB24:
			ret = DRPIXFMT_RGB;
			break;
		default:
			break;
		}

		return ret;
	}

	DRCodecId convertFromAVCodecId(AVCodecID codecId) {
		auto ret = DRCodecId::DRCODEC_VIDEO_NONE;
		switch (codecId)
		{
		case AV_CODEC_ID_H264:
			ret = DRCODEC_VIDEO_H264;
			break;
		case AV_CODEC_ID_HEVC:
			ret = DRCODEC_VIDEO_HEVC;
			break;
		case AV_CODEC_ID_MPEG4:
			ret = DRCODEC_VIDEO_MPEG;
			break;
		case AV_CODEC_ID_AAC:
			ret = DRCODEC_AUDIO_AAC;
			break;
		case AV_CODEC_ID_PCM_ALAW:
			ret = DRCODEC_AUDIO_G711A;
			break;
		case AV_CODEC_ID_PCM_MULAW:
			ret = DRCODEC_AUDIO_G711U;
			break;
		default:
			break;
		}

		return ret;
	}
}

#endif // DRSDK_MEDIA_HELPER_H