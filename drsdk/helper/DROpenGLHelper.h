#ifndef DRSDK_OPENGL_HELPER_H
#define DRSDK_OPENGL_HELPER_H

#include <string>
#include "DRDecoderBasicDef.h"

namespace drsdk
{
	bool DRDumpOpenGLTexture(unsigned int texId, DRSizei size, DRPixelFormat fmt, const std::string& path);
}

#endif //DRSDK_OPENGL_HELPER_H