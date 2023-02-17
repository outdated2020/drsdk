#ifndef DRSDK_PIPELINE_POOL_H
#define DRSDK_PIPELINE_POOL_H

#include <memory>
#include <queue>
#include <mutex>
#include <condition_variable>

namespace drsdk {
	class DRPipelinePool;
	class DRPipelineResource {
	public:
		DRPipelineResource(std::shared_ptr<DRPipelinePool> pool, int resourceId);
		~DRPipelineResource();

	private:
		std::weak_ptr<DRPipelinePool> m_pool;
		int m_resourceId = -1;
	};

	class DRPipelinePool : public std::enable_shared_from_this<DRPipelinePool>{
	public:
		DRPipelinePool(int capacity = 6);
		~DRPipelinePool();

		bool tryGetPipelineResource(std::shared_ptr<DRPipelineResource>& resource);

		bool getPipelineResource(std::shared_ptr<DRPipelineResource>& resource);

		bool releasePipelineResource(int resourceId);

		void stop();

	private:
		std::queue<int> m_resourcePool;
		std::mutex m_poolMtx;
		std::condition_variable m_cv;
		std::atomic_bool m_bStop{ false };
	};
}

#endif //DRSDK_PIPELINE_POOL_H