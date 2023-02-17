#ifndef DR_BASE_PIPELINE
#define DR_BASE_PIPELINE

#include "DRBaseAllocator.h"
#include "DRMessage.h"
#include "DRPipelinePool.h"

namespace drsdk {

	class IDRBasePipeline
	{
	public:
		IDRBasePipeline() {};
		virtual ~IDRBasePipeline() {};

		virtual void setMediaTime(int64_t mediaTime) {
			m_mediaTime = mediaTime;
		}

		virtual int64_t getMediaTime() const {
			return m_mediaTime;
		}

		virtual bool isSeek() {
			return flag | DRPIPELINE_FLAG_SEEK;
		}

		void setPipelineResource(std::shared_ptr<DRPipelineResource>& resource) {
			m_pipelineResoure = resource;
		}

	public:
		int64_t flag = 0;
		int64_t msg = 0;

	private:
		int64_t m_mediaTime = 0;
		std::string m_url;
		std::shared_ptr<DRPipelineResource> m_pipelineResoure;
	};
}

#endif // !DR_BASE_PIPELINE
