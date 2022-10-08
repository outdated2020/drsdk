#ifndef DRSDK_H
#define DRSDK_H

#include "DRBasicDef.h"
#include "DRPlayer.h"
#include <memory>

DRSDK_API std::shared_ptr<drsdk::IDRPlayer>  DRSDK_CreatePlayer();

DRSDK_API bool DRSDK_DeletePlayer(std::shared_ptr<drsdk::IDRPlayer>& player);

#endif //DRSDK_H