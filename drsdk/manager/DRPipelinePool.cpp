#include "DRPipelinePool.h"

namespace drsdk {
	DRPipelineResource::DRPipelineResource(std::shared_ptr<DRPipelinePool> pool, int resourceId)
	{
		m_pool = pool;
		m_resourceId = resourceId;
	}
	DRPipelineResource::~DRPipelineResource()
	{
		if (auto poolEntry = m_pool.lock()) {
			poolEntry->releasePipelineResource(m_resourceId);
		}
	}

	DRPipelinePool::DRPipelinePool(int capacity)
	{
		for (int i = 0; i < capacity; ++i) {
			m_resourcePool.push(i);
		}
	}

	DRPipelinePool::~DRPipelinePool()
	{
		stop();
	}

	bool DRPipelinePool::tryGetPipelineResource(std::shared_ptr<DRPipelineResource>& resource)
	{
		std::unique_lock<std::mutex> lk(m_poolMtx);

		if (m_resourcePool.empty()) {
			return false;
		}

		auto resourceId = m_resourcePool.front();
		m_resourcePool.pop();

		auto res = std::make_shared<DRPipelineResource>(shared_from_this(), resourceId);
		if (res) {
			resource = res;
			return true;
		}

		return false;
	}
	bool DRPipelinePool::getPipelineResource(std::shared_ptr<DRPipelineResource>& resource)
	{
		std::unique_lock<std::mutex> lk(m_poolMtx);

		if (!m_resourcePool.empty()) {
			auto resourceId = m_resourcePool.front();
			m_resourcePool.pop();
			auto res = std::make_shared<DRPipelineResource>(shared_from_this(), resourceId);
			resource = res;
			return true;
		}
		else {
			m_cv.wait(lk, [this]() {
				return m_resourcePool.size() > 0 || m_bStop;
				});

			if (m_bStop) {
				return false;
			}

			auto resourceId = m_resourcePool.front();
			m_resourcePool.pop();
			auto res = std::make_shared<DRPipelineResource>(shared_from_this(), resourceId);
			resource = res;
			return true;
		}

		return false;
	}
	bool DRPipelinePool::releasePipelineResource(int resourceId)
	{
		std::unique_lock<std::mutex> lk(m_poolMtx);

		m_resourcePool.push(resourceId);
		m_cv.notify_one();

		return false;
	}
	void DRPipelinePool::stop()
	{
		m_bStop.store(true);

		m_cv.notify_all();
	}
}
