#include "DRMediaHelper.h"

namespace drsdk
{
	DRPixelFormat convertFromAVPixFmt(AVPixelFormat fmt)
	{
		auto ret = DRPixelFormat::DRPIXFMT_NONE;
		switch (fmt)
		{
		case AV_PIX_FMT_YUV420P:
			ret = DRPIXFMT_YUV420P;
			break;
		case AV_PIX_FMT_YUV420P10LE:
			ret = DRPIXFMT_YUV420P10LE;
			break;
		case AV_PIX_FMT_YUV422P10LE:
			ret = DRPIXFMT_YUV422P10LE;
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

	AVPixelFormat convertToAVPixFmt(DRPixelFormat fmt) {
		auto ret = AV_PIX_FMT_YUV420P;
		switch (fmt)
		{
		case drsdk::DRPIXFMT_NONE:
			break;
		case drsdk::DRPIXFMT_YUV420P:
			ret = AV_PIX_FMT_YUV420P;
			break;
		case drsdk::DRPIXFMT_NV12:
			ret = AV_PIX_FMT_NV12;
			break;
		case drsdk::DRPIXFMT_NV21:
			ret = AV_PIX_FMT_NV21;
			break;
		case drsdk::DRPIXFMT_RGB:
			ret = AV_PIX_FMT_RGB24;
			break;
		case drsdk::DRPIXFMT_RGBA:
			ret = AV_PIX_FMT_RGBA;
			break;
		case drsdk::DRPIXFMT_BGRA:
			ret = AV_PIX_FMT_BGRA;
			break;
		default:
			break;
		}

		return ret;
	}

	AVCodecID convertToAVCodecId(DRCodecId codecId)
	{
		auto ret = AV_CODEC_ID_NONE;
		switch (codecId)
		{
		case drsdk::DRCODEC_VIDEO_NONE:
			break;
		case drsdk::DRCODEC_VIDEO_H264:
			ret = AV_CODEC_ID_H264;
			break;
		case drsdk::DRCODEC_VIDEO_HEVC:
			ret = AV_CODEC_ID_HEVC;
			break;
		case drsdk::DRCODEC_VIDEO_MPEG:
			ret = AV_CODEC_ID_MPEG4;
			break;
		case drsdk::DRCODEC_AUDIO_NONE:
			break;
		case drsdk::DRCODEC_AUDIO_G711A:
			ret = AV_CODEC_ID_PCM_ALAW;
			break;
		case drsdk::DRCODEC_AUDIO_G711U:
			ret = AV_CODEC_ID_PCM_MULAW;
			break;
		case drsdk::DRCODEC_AUDIO_G726:
			ret = AV_CODEC_ID_ADPCM_G726;
			break;
		case drsdk::DRCODEC_AUDIO_AAC:
			ret = AV_CODEC_ID_AAC;
			break;
		default:
			break;
		}

		return ret;
	}
	DRCodecId convertFromAVCodecId(AVCodecID codecId)
	{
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

	int calcBitsPerPixel(DRPixelFormat fmt) {
		return 0;
	}
}

