#include "DRGraph.h"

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
    return DRResult();
}

DRResult DRGraph::insertUnit(std::string afterUnitName, std::string insertUnitName, std::shared_ptr<IDRBaseUnit>)
{
    return DRResult();
}

DRResult DRGraph::ready()
{
    DRGLThreadInitParam param;
    param.hWnd = m_hWin;
    m_pGLThread = std::make_shared<DRGLThread>(&param);
    m_pGLThread->start();
    return DRR_OK;
}

DRResult DRGraph::play()
{
    return DRResult();
}

DRResult DRGraph::seek(int64_t timeStamp)
{
    return DRResult();
}

DRResult DRGraph::pause()
{
    return DRResult();
}

DRResult DRGraph::stop()
{
    return DRResult();
}
