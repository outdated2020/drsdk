#ifndef DRSDK_GRAPH_H
#define DRSDK_GRAPH_H

#include <queue>

#include "DRBaseUnit.h"
#include "DRBaseThread.h"
#include "DRGLThread.h"

namespace drsdk
{
	struct DRUnitConfig {
		std::queue<IDRBaseUnit> units;
		void* hWnd;
	};

	struct DRUnitInfo {
		std::string unitName;
		std::shared_ptr<IDRBaseUnit> unit;
	};

	class DRGraph
	{
	public:
		DRGraph();
		virtual ~DRGraph();

		virtual void setWin(void* hWnd) {
			m_hWin = hWnd;
		};

		virtual DRResult createUnits(const DRUnitConfig& config);

		virtual DRResult insertUnit(std::string afterUnitName, std::string insertUnitName, std::shared_ptr<IDRBaseUnit>);

		virtual DRResult ready();

		virtual DRResult play();

		virtual DRResult seek(int64_t timeStamp);

		virtual DRResult pause();

		virtual DRResult stop();

	private:
		std::vector<DRUnitInfo> units;
		std::shared_ptr<IDRBaseThread> m_pTaskThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pGLThread = nullptr;

		std::function<void()> m_seekTask;
		std::function<void()> m_playTask;

		void* m_hWin = nullptr;
	};
}

#endif	//DRSDK_GRAPH_H
