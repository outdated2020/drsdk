#include "DRGraph.h"

#include "DRGLThread.h"
#include "DRTaskThread.h"
#include "DRVideoPipeline.h"
#include "DRAudioPipeline.h"
#include "DRVideoReaderUnit.h"
#include "DRRenderUnit.h"
#include "DRAudioPipeline.h"
#include "DRAudioReaderUnit.h"
#include "DRAudioRenderUnit.h"
#include "DRAudioFreqCalcUnit.h"

#include "DRInputBaseNode.hpp"

const std::string videoReaderUnitName = "video reader unit";
const std::string videoRenderUnitName = "vidoe render unit";
const std::string audioReaderUnitName = "audio reader unit";
const std::string audioRenderUnitName = "audio render unit";
const std::string audioFreqCalcUnitName = "audio freq calc unit";

using namespace drsdk;

DRGraph::DRGraph()
{

}

DRGraph::~DRGraph()
{
    stop();
    m_pContext->pause();
    m_pContext->stop();
    m_pContext = nullptr;
}

DRResult DRGraph::createUnits(const DRUnitConfig& config)
{
    m_hWin = config.hWnd;
	DRGraphContextInitParam param;
	param.hWnd = m_hWin;
	param.parentGraph = shared_from_this();
	m_pContext = std::make_shared<DRGraphContext>(param);

    //make shared unit
    std::shared_ptr<DRVideoReaderUnit> videoReaderUnit = std::make_shared<DRVideoReaderUnit>(m_pContext);
    videoReaderUnit->init();

    auto videoRenderUnit = std::make_shared<DRRenderUnit>(m_pContext);
    videoRenderUnit->init();

    //connect unit
    //videoReaderUnit->connectUnit(videoRenderUnitName, std::dynamic_pointer_cast<IDRBaseUnit>(videoRenderUnit));

    //put unit into map
    m_videoUnits[videoReaderUnitName] = std::move(videoReaderUnit);
    m_videoGPUUnits.insert_or_assign(videoRenderUnitName, std::move(videoRenderUnit));

    //alloc audio unit
	auto audioReaderUnit = std::make_shared<DRAudioReaderUnit>(m_pContext);
	audioReaderUnit->init();

	auto audioRenderUnit = std::make_shared<DRAudioRenderUnit>(m_pContext);
	audioRenderUnit->init();

    audioReaderUnit->connectUnit(audioRenderUnitName, std::dynamic_pointer_cast<IDRBaseUnit>(audioRenderUnit));

    std::shared_ptr<IDRBaseUnit> audioFreqCalcUnit = std::make_shared<DRAudioFreqCalcUnit>(m_pContext);
    audioFreqCalcUnit->init();

    audioRenderUnit->connectUnit(audioFreqCalcUnitName, audioFreqCalcUnit);

	m_audioUnits[audioReaderUnitName] = std::move(audioReaderUnit);
	m_audioUnits[audioRenderUnitName] = std::move(audioRenderUnit);
    m_audioUnits[audioFreqCalcUnitName] = std::move(audioFreqCalcUnit);

    return DRR_OK;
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

DRResult drsdk::DRGraph::enableHWDecoder(bool bEnable)
{
    return DRResult();
}

DRResult DRGraph::ready()
{
    setCommand();

    setState(DRGRAPH_READY);

    m_pipelinePool = std::make_shared<DRPipelinePool>();

    return DRR_OK;
}

DRResult DRGraph::play()
{
	auto state = getState();
	if ((state != DRGRAPH_PAUSE && state != DRGRAPH_READY) || state == DRGRAPH_PLAY) {
        return DRR_INVALID_STATE;
	}

    setState(DRGRAPH_PLAY);

    for (auto& unit : m_videoUnits) {
        unit.second->run();
    }

	for (auto& unit : m_audioUnits) {
		unit.second->run();
	}

	//m_pContext->runAsync(nullptr, m_videoPlayTask, false);
	//m_pContext->runAsync("audio decode name", nullptr, m_audioPlayTask);

    m_pContext->runAsync(DRTaskType_VideoDecode, nullptr, m_videoPlayTask);
    m_pContext->runAsync(DRTaskType_AudioDecode, nullptr, m_audioPlayTask);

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

    m_pContext->pause();

    m_pContext->runSync(nullptr, [this](std::any) {
        for (auto& unit : m_videoUnits) {
            unit.second->stop();
        }

        for (auto& unit : m_videoGPUUnits) {
            unit.second->stop();
        }

        for (auto& unit : m_audioUnits) {
            unit.second->stop();
        }
        }, true);

    return DRResult();
}

void DRGraph::addListener(std::shared_ptr<IDRListener>& listener)
{
    m_pContext->addListener(listener);
}

DRResult DRGraph::setCommand()
{
    m_seekTask = [this](std::any) {
        auto state = getState();
        if (state != DRGRAPH_PAUSE && state != DRGRAPH_READY) {
            return;
        }

        setState(DRGRAPH_SEEK);

        auto iter = m_videoUnits.find("reader unit");
        if (iter == m_videoUnits.end()) {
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

    m_videoPlayTask = [this](std::any) {
        
		auto iter = m_videoUnits.find(videoReaderUnitName);
		if (iter == m_videoUnits.end()) {
			return;
		}

        m_mediaTime += (1000000 / fps);
        auto pipeline = std::make_shared<DRVideoPipeline>();

        std::shared_ptr<DRPipelineResource> resourece;
        if (!m_pipelinePool->getPipelineResource(resourece)) {
            return;
        }

        pipeline->setPipelineResource(resourece);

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
			//m_pContext->runAsync(pipeline, m_videoRenderTask, true);
            m_pContext->runAsync(DRTaskType_VideoRender, pipeline, m_videoRenderTask);
		}

		if (m_pContext) {
			//m_pContext->runAsync(nullptr, m_videoPlayTask, true);
            m_pContext->runAsync(DRTaskType_VideoDecode, nullptr, m_videoPlayTask);
		}

    };

    m_videoRenderTask = [this](std::any param) {
        if (!param.has_value()) {
            return;
        }
        auto pipeline = std::any_cast<std::shared_ptr<DRVideoPipeline>>(param);

        auto renderUnitIter = m_videoGPUUnits.find(videoRenderUnitName);
        if (renderUnitIter == m_videoGPUUnits.end()) {
            return;
        }

        renderUnitIter->second->pipelineProcess(pipeline);
    };

    m_audioPlayTask = [this](std::any) {
		auto state = getState();
		if (state != DRGRAPH_PAUSE && state != DRGRAPH_READY && state != DRGRAPH_PLAY) {
			return;
		}

		setState(DRGRAPH_PLAY);

		auto iter = m_audioUnits.find(audioReaderUnitName);
		if (iter == m_audioUnits.end()) {
			return;
		}

		m_mediaTime += (1000000 / fps);
		auto pipeline = std::make_shared<DRAudioPipeline>();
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
            m_pContext->runAsync(DRTaskType_AudioDecode, nullptr, m_audioPlayTask);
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
