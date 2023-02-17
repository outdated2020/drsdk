#ifndef DRSDK_VIDEO_PIPELINE_H
#define DRSDK_VIDEO_PIPELINE_H

#include <vector>
#include <string>

#include "DRBasePipeline.h"
#include "DRBaseVideoFrame.h"
#include "DRBaseThread.h"
#include "DRGraphContext.h"
#include "DRPipelinePool.h"

namespace drsdk
{
	class DRVideoPipeline : public IDRBasePipeline
	{
	public:
		DRVideoPipeline() {};
		virtual ~DRVideoPipeline() {};
		void setPipelineResource(std::shared_ptr<DRPipelineResource>& resource);

	public:
		std::shared_ptr<IDRVideoFrame> frame = nullptr;
		std::shared_ptr<DRGraphContext> pcontext = nullptr;
		std::vector<std::string> clips;

	private:
		std::shared_ptr<DRPipelineResource> m_pipelineResoure;
	};
}

#endif // DRSDK_VIDEO_PIPELINE_H