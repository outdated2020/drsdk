#ifndef DRSDK_UTILS
#define DRSDK_UTILS

#include "DRLog.h"

#define RETURN_IF_EQUAL(data, cond, val)	\
	do{									\
	if(data == cond){					\
		LOG_WARN("%s is %d", #data, cond);	\
		return val;						\
		}								\
	} while (0);

#define RETURN_IF_NULL(data, val) RETURN_IF_EQUAL(data, nullptr, val);

#define SAFE_DELETE(pointer) if(!pointer){delete potiner; pointer = nullptr;}

#define SAFE_RELEASE(pointer) if(pointer){pointer->Release(); pointer = nullptr;}

void doAssert();

#define DR_ASSERT(cond) \
	if(!(cond)){			\
		DRLOGW("%s failed!", #cond)	\
		doAssert();		\
	}

#endif //DRSDK_UTILS