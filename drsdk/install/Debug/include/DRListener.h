#ifndef DRSDK_LISTENER_H
#define DRSDK_LISTENER_H

#include <string>

namespace drsdk
{
	class IDRListener {
	public:
		IDRListener() {};
		virtual ~IDRListener() {};

		virtual void onInfo(std::string what, int64_t param1 = 0, int64_t param2 = 0, int64_t param3 = 0) = 0;
		virtual void onError() = 0;
	};
}

#endif //DRSDK_LISTENER_H
