#ifndef DRSDK_AVPACKET_H
#define DRSDK_AVPACKET_H

#include <string>
#include <map>
#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"

namespace drsdk
{
	struct DRBasicStreamInfo {
		DRCodecId codecId;
		int64_t duration;
		int64_t bitRate;
		int streamIndex;
	};

	struct DRVideoStreamInfo : DRBasicStreamInfo {
		int profile;
		int level;
		int width;
		int height;
		DRPixelFormat pix_fmt;
		DRRational frameRate;
		DRColorRange colorRange;
		DRColorSpace colorSpace;
	};

	struct DRAudioStreamInfo : DRBasicStreamInfo {
		DRAudioSampleFormat smpFmt;
		uint64_t channelLayout;
		int sampleRate;
		int channelNum;
	};

	struct DRAVMediaInfo {
		std::string url;
		std::map<int, DRVideoStreamInfo> videoInfos;
		std::map<int, DRAudioStreamInfo> audoInfos;
	};
}

#endif // !DRSDK_AVPACKET_H
