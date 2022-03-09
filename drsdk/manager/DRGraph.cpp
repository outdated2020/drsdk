#include "DRGraph.h"

#include "DRGLThread.h"
#include "DRTaskThread.h"
#include "DRVideoPipeline.h"
#include "DRVideoReaderUnit.h"

using namespace drsdk;

DRGraph::DRGraph()
{

}

DRGraph::~DRGraph()
{

}

DRResult DRGraph::createUnits(const DRUnitConfig& config)
{
    m_hWin = config.hWnd;

    std::shared_ptr<DRVideoReaderUnit> unit = std::make_shared<DRVideoReaderUnit>();
    unit->init();
    
    DRUnitInfo info;
    info.unitName = "video reader unit";
    info.unit = std::move(unit);

    m_units["reader unit"] = info;

    return DRResult();
}

DRResult DRGraph::insertUnit(std::string afterUnitName, std::string insertUnitName, std::shared_ptr<IDRBaseUnit>)
{
    return DRResult();
}

DRResult DRGraph::setResource(const std::string& pPath)
{
    clips.push_back(pPath);
    return DRResult();
}

DRResult DRGraph::ready()
{
    DRGLThreadInitParam param;
    param.hWnd = m_hWin;
    m_pGLThread = std::make_shared<DRGLThread>(&param);
    m_pGLThread->start();

    DRTaskThreadInitParam threadParam;
    threadParam.threadNum = 2;
    threadParam.threadName = "normal thread";
    m_pTaskThread = std::make_shared<DRTaskThread>(&threadParam);
    m_pTaskThread->start();

    setCommand();

    setState(DRGRAPH_READY);

    return DRR_OK;
}

DRResult DRGraph::play()
{
    m_pTaskThread->runAsync(m_playTask);
    return DRResult();
}

DRResult DRGraph::seek(int64_t timeStamp)
{
    m_mediaTime = timeStamp;
    m_pTaskThread->runSync(m_seekTask);
    return DRResult();
}

DRResult DRGraph::pause()
{
    return DRResult();
}

DRResult DRGraph::stop()
{
    setState(DRGRAPH_STOP);

    return DRResult();
}

DRResult DRGraph::setCommand()
{
    m_seekTask = [this]() {
        auto state = getState();
        if (state != DRGRAPH_PAUSE && state != DRGRAPH_READY) {
            return;
        }

        setState(DRGRAPH_SEEK);

        auto iter = m_units.find("reader unit");
        if (iter == m_units.end()) {
            return;
        }

        auto pipeline = std::make_shared<DRVideoPipeline>();
        pipeline->flag |= DRPIPELINE_FLAG_SEEK;
        pipeline->m_pGLThread = m_pGLThread;
        pipeline->m_pTaskThread = m_pTaskThread;
        pipeline->setMediaTime(m_mediaTime);

        auto readerUnit = iter->second.unit;
        readerUnit->pipelineProcess(pipeline);

        setState(DRGRAPH_PAUSE);
    };

    m_playTask = [this]() {
        auto state = getState();
        if (state != DRGRAPH_PAUSE && state != DRGRAPH_READY && state != DRGRAPH_PLAY) {
            return;
        }

        setState(DRGRAPH_PLAY);

		auto iter = m_units.find("reader unit");
		if (iter == m_units.end()) {
			return;
		}

        m_mediaTime += (1000000 / fps);
        auto pipeline = std::make_shared<DRVideoPipeline>();
        pipeline->flag |= DRPIPELINE_FLAG_PLAY;
		pipeline->m_pGLThread = m_pGLThread;
		pipeline->m_pTaskThread = m_pTaskThread;
        pipeline->setMediaTime(m_mediaTime);
        pipeline->clips = this->clips;

		auto readerUnit = iter->second.unit;
		readerUnit->pipelineProcess(pipeline);

        m_pTaskThread->runAsync(m_playTask);
    };

    return DRR_OK;
}

DRGraphState DRGraph::getState() const
{
    return m_graphState.load();
}

DRResult DRGraph::setState(DRGraphState state)
{
    m_graphState.store(state);
    return DRR_OK;
}
