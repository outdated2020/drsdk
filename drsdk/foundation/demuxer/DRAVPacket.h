#ifndef DRSDK_AVPACKET_H
#define DRSDK_AVPACKET_H

extern "C" {
#include "libavformat/avformat.h"
#include "libavcodec/avcodec.h"
}

#include <string>
#include <map>
#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"

namespace drsdk
{

	struct DRVideoStreamInfo{
		int width;
		int height;
		DRCodecId codecId;
		DRPixelFormat pixFmt;
		int64_t duration;
		int64_t bitRate;
		int frameRate;
	};

	struct DRAudioStreamInfo {
		DRCodecId codecId;
		DRAudioSampleFormat smpFmt;
		int64_t duration;
		int64_t bitRate;
		int sampleRate;
		int channelNum;
	};

	struct DRAVMediaInfo {
		std::string path;
		std::map<int, DRVideoStreamInfo> videoInfos;
		std::map<int, DRAudioStreamInfo> audoInfos;
	};
}

#endif // !DRSDK_AVPACKET_H
