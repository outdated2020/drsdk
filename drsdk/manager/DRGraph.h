#ifndef DRSDK_GRAPH_H
#define DRSDK_GRAPH_H

#include <queue>
#include <atomic>
#include <string>
#include <vector>

#include "DRBaseUnit.h"
#include "DRBaseThread.h"
#include "DRGraphContext.h"
#include "DRPipelinePool.h"

namespace drsdk
{
	struct DRUnitConfig {
		std::queue<IDRBaseUnit> units;
		void* hWnd;
		float fps = 25;
	};

	struct DRUnitInfo {
		std::string unitName;
		std::shared_ptr<IDRBaseUnit> unit;
	};

	enum DRGraphState {
		DRGRAPH_NONE = 0,
		DRGRAPH_CREATE,
		DRGRAPH_READY,
		DRGRAPH_PLAY,
		DRGRAPH_PAUSE,
		DRGRAPH_SEEK,
		DRGRAPH_STOP,
	};

	struct DRUserConfig {
		bool bEnableHWDecode;

	};

	class DRGraph : public std::enable_shared_from_this<DRGraph>
	{
	public:
		DRGraph();
		virtual ~DRGraph();

		virtual void setWin(void* hWnd) {
			m_hWin = hWnd;
		};

		virtual DRResult createUnits(const DRUnitConfig& config);

		virtual DRResult insertUnit(std::string afterUnitName, std::string insertUnitName, std::shared_ptr<IDRBaseUnit>);

		virtual DRResult setResource(const std::string& pPath);

		virtual DRResult enableHWDecoder(bool bEnable);

		virtual DRResult ready();

		virtual DRResult play();

		virtual DRResult seek(int64_t timeStamp);

		virtual DRResult pause();

		virtual DRResult stop();

		virtual void addListener(std::shared_ptr<IDRListener>& listener);

	private:
		DRResult setCommand();

		DRGraphState getState() const;

		DRResult setState(DRGraphState state);

	private:
		std::map<std::string, std::shared_ptr<IDRBaseUnit>> m_videoUnits;
		std::map<std::string, std::shared_ptr<IDRBaseUnit>> m_videoGPUUnits;
		std::map<std::string, std::shared_ptr<IDRBaseUnit>> m_audioUnits;
		
		std::shared_ptr<DRGraphContext> m_pContext = nullptr;

		std::function<void(std::any)> m_seekTask;
		std::function<void(std::any)> m_videoPlayTask;
		std::function<void(std::any)> m_videoRenderTask;
		std::function<void(std::any)> m_audioPlayTask;

		void* m_hWin = nullptr;

		std::atomic<DRGraphState> m_graphState{ DRGRAPH_NONE };

		//后续使用timeline表示
		std::vector<std::string> clips;

		float fps = 25;
		int64_t m_mediaTime = 0;

		std::shared_ptr<DRPipelinePool> m_pipelinePool;
	};
}

#endif	//DRSDK_GRAPH_H
