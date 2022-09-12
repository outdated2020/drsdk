#include "DRUtils.h"

#ifdef WIN32
#include "windows.h"
#include "debugapi.h"
#endif

void doAssert() {
#if defined(WIN32) && defined(_DEBUG)
	DebugBreak();
#endif
}