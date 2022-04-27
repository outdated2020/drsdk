#include "DRGraph.h"

#include "DRGLThread.h"
#include "DRTaskThread.h"
#include "DRVideoPipeline.h"
#include "DRVideoReaderUnit.h"
#include "DRRenderUnit.h"

using namespace drsdk;

DRGraph::DRGraph()
{

}

DRGraph::~DRGraph()
{
    stop();
    m_pContext->stop();
    m_pContext = nullptr;
}

DRResult DRGraph::createUnits(const DRUnitConfig& config)
{
    m_hWin = config.hWnd;

    //make shared unit
    std::shared_ptr<DRVideoReaderUnit> readerUnit = std::make_shared<DRVideoReaderUnit>();
    readerUnit->init();

    std::shared_ptr<DRRenderUnit> renderUnit = std::make_shared<DRRenderUnit>();
    renderUnit->init();

    //connect unit
    readerUnit->connectUnit("render unit", std::dynamic_pointer_cast<IDRBaseUnit>(renderUnit));

    //put unit into map
    m_units["reader unit"] = std::move(readerUnit);
    m_units["render unit"] = std::move(renderUnit);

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
    DRGraphContextInitParam param;
    param.hWnd = m_hWin;
    param.parentGraph = this;
    m_pContext = std::make_shared<DRGraphContext>(param);

    setCommand();

    setState(DRGRAPH_READY);

    return DRR_OK;
}

DRResult DRGraph::play()
{
    m_pContext->runAsync(nullptr, m_playTask, true);
    return DRResult();
}

DRResult DRGraph::seek(int64_t timeStamp)
{
    m_mediaTime = timeStamp;
    m_pContext->runAsync(nullptr, m_seekTask, true);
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
    m_seekTask = [this](std::any) {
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
        pipeline->pcontext = m_pContext;
        pipeline->setMediaTime(m_mediaTime);

        auto readerUnit = iter->second;
        readerUnit->pipelineProcess(pipeline);

        setState(DRGRAPH_PAUSE);
    };

    m_playTask = [this](std::any) {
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
        pipeline->pcontext = m_pContext;
        pipeline->setMediaTime(m_mediaTime);
        pipeline->clips = this->clips;

        auto readerUnit = iter->second;
		auto ret = readerUnit->pipelineProcess(pipeline);
        if (ret == DRR_PROCESS_FINISH) {
            return;
        }

        if (m_pContext) {
            m_pContext->runAsync(nullptr, m_playTask, true);
        }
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
