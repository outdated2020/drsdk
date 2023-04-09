#ifndef DRSDK_LISTENER_H
#define DRSDK_LISTENER_H

#include <string>
#include "DRMsgDef.h"

namespace drsdk
{
	class IDRListener {
	public:
		IDRListener() {};
		virtual ~IDRListener() {};

		virtual void onInfo(std::shared_ptr<DRMsgBaseCbInfo> cbInfo) = 0;
		virtual void onError() = 0;
	};
}

#endif //DRSDK_LISTENER_H
