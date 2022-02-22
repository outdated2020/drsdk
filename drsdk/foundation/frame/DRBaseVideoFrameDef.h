#ifndef DRSDK_BASE_VIDEO_FRAME_DEF_H
#define DRSDK_BASE_VIDEO_FRAME_DEF_H

struct DRImageBuffer {
	uint8_t* data[4] = { nullptr, nullptr, nullptr, nullptr };
	int pitch[4] = { 0,0,0,0 };
};

#endif //DRSDK_BASE_VIDEO_FRAME_DEF_H
