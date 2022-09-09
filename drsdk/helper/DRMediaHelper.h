#ifndef DRSDK_MEDIA_HELPER_H
#define DRSDK_MEDIA_HELPER_H

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
extern "C"
{
#include "libavutil/pixfmt.h"
#include "libavcodec/avcodec.h"
}

namespace drsdk
{
	DRPixelFormat convertFromAVPixFmt(AVPixelFormat fmt);

	AVPixelFormat convertToAVPixFmt(DRPixelFormat fmt);

	AVCodecID convertToAVCodecId(DRCodecId codecId);

	DRCodecId convertFromAVCodecId(AVCodecID codecId);
}

#endif // DRSDK_MEDIA_HELPER_H