#ifndef DRSDK_VIDEO_PIPELINE_H
#define DRSDK_VIDEO_PIPELINE_H

#include <vector>
#include <string>

#include "DRBasePipeline.h"
#include "DRBaseVideoFrame.h"
#include "DRBaseThread.h"

namespace drsdk
{
	class DRVideoPipeline : public IDRBasePipeline
	{
	public:
		DRVideoPipeline() {};
		~DRVideoPipeline() {};

	public:
		std::shared_ptr<IDRVideoFrame> frame = nullptr;
		std::shared_ptr<IDRBaseThread> m_pGLThread = nullptr;
		std::shared_ptr<IDRBaseThread> m_pTaskThread = nullptr;
		std::vector<std::string> clips;
	};
}

#endif // DRSDK_VIDEO_PIPELINE_H