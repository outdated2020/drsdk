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
    return DRResult();
}

DRResult DRGraph::insertUnit(std::string afterUnitName, std::string insertUnitName, std::shared_ptr<IDRBaseUnit>)
{
    return DRResult();
}

DRResult DRGraph::ready()
{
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
