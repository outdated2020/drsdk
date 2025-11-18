#ifndef DRSDK_UTILS
#define DRSDK_UTILS

#include "DRLog.h"
#include "DRDecoderBasicDef.h"

#ifdef WIN32
#include "windows.h"
#include "debugapi.h"
#endif

#define RETURN_IF_EQUAL(data, cond, val)	\
	if(data == cond){						\
		LOG_WARN("%s is %d", #data, cond);	\
		return val;							\
	}

#define RETURN_IF_NULL(data, val) RETURN_IF_EQUAL(data, nullptr, val);

#define SAFE_DELETE(pointer) if(!pointer){delete potiner; pointer = nullptr;}

#define SAFE_RELEASE(pointer) if(pointer){pointer->Release(); pointer = nullptr;}

#define SAFE_RELEASEANDGETADDRESSOF(pointer) if(pointer){pointer.ReleaseAndGetAddressOf();pointer = nullptr;}

#if WIN32
#define DR_ASSERT(cond) \
	if(!(cond)){			\
		DRLOGW("%s failed!", #cond)	\
		DebugBreak();	\
	}
#endif

namespace drsdk {
	DRSizei getWndSize(void* hWnd);
}

#endif //DRSDK_UTILS