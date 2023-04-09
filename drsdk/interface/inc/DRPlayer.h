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
		DRColor<uint8_t>	backGroudColor{ 0,0,0,0 };	//背景色
		DRColorSpace colorSpace;
		float fps = 25.0f;
		DRPlayerInitParam();
	};

	enum DRPlayerState {
		DRPLAYER_NONE,
		DRPLAYER_INITED,
		DRPLAYER_PREPREDED,
		DRPLAYER_PLAYING,
		DRPLAYER_PAUSE,
		DRPLAYER_STOP,
	};

	class IDRPlayer
	{
	public:
		IDRPlayer() {};
		virtual ~IDRPlayer() {};

		virtual DRResult setConfig(const DRPlayerInitParam& param) = 0;

		virtual DRResult setListener(std::shared_ptr<IDRListener> listener) = 0;

		virtual DRResult setWindow(const void* HWND) = 0;

		virtual DRResult resizeWindow(int64_t width, int64_t height) = 0;

		virtual DRResult init() = 0;

		/*
			设置输入源与显示坐标
		*/
		virtual DRResult setPlaySource(const char* pPath, DRRect<float>& displayArea) = 0;

		virtual DRResult getPipelineGraph() = 0;

		virtual DRResult updatePipelineGraph() = 0;

		/*
			建立内部数据结构
		*/
		virtual DRResult prepare() = 0;

		virtual DRResult play() = 0;

		virtual DRResult seek(int64_t timestamp) = 0;

		virtual DRResult pause() = 0;

		virtual DRResult stop() = 0;

		virtual DRPlayerState getState() const = 0;
	};
}

#endif //DRSDK_PLAYER_H
