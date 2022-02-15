#include "DRSDK.h"
#include "DRPlayerImpl.h"

std::shared_ptr<drsdk::IDRPlayer> DRSDK_CreatePlayer()
{
	std::shared_ptr<drsdk::DRPlayerImpl> player = std::make_shared<drsdk::DRPlayerImpl>();
	return std::dynamic_pointer_cast<drsdk::IDRPlayer>(player);
}