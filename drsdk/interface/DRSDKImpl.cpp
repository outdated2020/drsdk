#include "DRSDK.h"
#include "DRPlayerImpl.h"
#include "DRLog.h"

#ifdef WIN32
#include <Windows.h>
BOOL WINAPI DllMain(HANDLE hDllHandle, DWORD dwReason, LPVOID lpreserved) {
	if (dwReason == DLL_PROCESS_ATTACH) {
		drsdk::DRLog::get_instance()->init("./DRSDK_LOG.txt", 4096);
	}

	return TRUE;
};
#endif


std::shared_ptr<drsdk::IDRPlayer> DRSDK_CreatePlayer()
{
	std::shared_ptr<drsdk::DRPlayerImpl> player = std::make_shared<drsdk::DRPlayerImpl>();
	return std::dynamic_pointer_cast<drsdk::IDRPlayer>(player);
}

DRSDK_API bool DRSDK_DeletePlayer(std::shared_ptr<drsdk::IDRPlayer>& player)
{
	if (player) {
		player = nullptr;
	}
	
	return  true;
}
