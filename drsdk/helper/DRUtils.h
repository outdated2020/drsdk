#ifndef DRSDK_UTILS
#define DRSDK_UTILS

#include "DRLog.h"

#define RETURN_IF_EQUAL(data, cond, val)	\
	if(data == cond){						\
		LOG_WARN("%s is %d", #data, cond);	\
		return val;							\
	}

#define RETURN_IF_NULL(data, val) RETURN_IF_EQUAL(data, nullptr, val);

#define SAFE_DELETE(pointer) if(!pointer){delete potiner; pointer = nullptr;}

#define SAFE_RELEASE(pointer) if(pointer){pointer->Release(); pointer = nullptr;}

#define SAFE_RELEASEANDGETADDRESSOF(pointer) if(pointer){pointer.ReleaseAndGetAddressOf();pointer = nullptr;}

void doAssert();

#define DR_ASSERT(cond) \
	if(!(cond)){			\
		DRLOGW("%s failed!", #cond)	\
		doAssert();		\
	}

#endif //DRSDK_UTILS