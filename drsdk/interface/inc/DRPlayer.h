#ifndef DRSDK_PLAYER_H
#define DRSDK_PLAYER_H

#include <functional>
#include <memory>
#include "DRBasicDef.h"
#include "DRListener.h"

namespace drsdk
{
	struct DRPlayerInitParam {
		DRDecodeType videoDeocdeType;
		DRRenderType videoRenderType;
		DRDecodeType audioDecodeType;
		DRRenderType audioRenderType;
		std::function<void(int64_t, bool)> seekDoneCallBack;	//后续单独使用Listen类进行回调
		DRPlayerInitParam();
	};

	class IDRPlayer
	{
	public:
		IDRPlayer() {};
		virtual ~IDRPlayer() {};

		virtual DRResult setConfig(const DRPlayerInitParam& param) = 0;

		virtual DRResult setListener(std::shared_ptr<IDRListener> listener) = 0;

		virtual DRResult setWindow(const void* HWND) = 0;

		virtual DRResult setPlaySource(const void* pPath, int64_t startTimeStamp, DRRect<float>& displayArea) = 0;

		virtual DRResult prepare() = 0;

		virtual DRResult play() = 0;

		virtual DRResult seek(int64_t timestamp) = 0;

		virtual DRResult pause() = 0;

		virtual DRResult stop() = 0;
	};
}

#endif //DRSDK_PLAYER_H