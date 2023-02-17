#include "DRVideoPipeline.h"

namespace drsdk {
	void DRVideoPipeline::setPipelineResource(std::shared_ptr<DRPipelineResource>& resource)
	{
		m_pipelineResoure = resource;
	}
}