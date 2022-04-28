#ifndef DRSDK_PNG_HELPER_H
#define DRSDK_PNG_HELPER_H

#include <string>
#include "DRDecoderBasicDef.h"

namespace drsdk
{
	bool DRWritePng(const DRSizei& size, DRPixelFormat fmt, uint8_t* data, const std::string& path);
}

#endif //DRSDK_PNG_HELPER_H