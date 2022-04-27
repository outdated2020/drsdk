#ifndef DRSDK_H
#define DRSDK_H

#include "DRBasicDef.h"
#include "DRPlayer.h"
#include <memory>

DRSDK_API std::shared_ptr<drsdk::IDRPlayer>  DRSDK_CreatePlayer();

#endif //DRSDK_H