#ifndef DR_BASE_UNIT
#define DR_BASE_UNIT

#include <map>
#include <memory>
#include <string>
#include "DRBasicDef.h"
#include "DRBasePipeline.h"
#include "DRMessage.h"

namespace drsdk {

	enum DRUnitType {
		UNIT_INPUT,
		UNIT_PROCESS,
		UNIT_OUTPUT,
	};

	class DRGraphContext;
	class IDRBaseUnit
	{
	public:
		IDRBaseUnit(std::shared_ptr<DRGraphContext> graphContext) : m_graphContext(graphContext){};
		virtual ~IDRBaseUnit() {};

		virtual DRResult init() = 0;

		virtual DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) = 0;

		//virtual DRResult postMessage(const DRMessage& msg) = 0;

		virtual DRResult run() = 0;

		virtual DRResult stop() = 0;

		virtual DRResult connectUnit(const std::string &unitName, const std::shared_ptr<IDRBaseUnit>& downUnit) {
			auto iter = m_downUnit.find(unitName);
			if (iter != m_downUnit.end()) {
				return DRR_UNIT_EXIST;
			}
			m_downUnit.insert(std::make_pair(unitName, downUnit));
			return DRR_OK;
		}

		virtual DRResult removeUnit(const std::string& unitName) {
			auto iter = m_downUnit.find(unitName);
			if (iter != m_downUnit.end()) {
				m_downUnit.erase(iter);
			}

			return DRR_OK;
		}

		virtual void setUUID(std::string UUID) {
			m_uuid = std::move(UUID);
		}

		virtual DRResult pipelineProcess(std::shared_ptr<IDRBasePipeline> pipeline) {
			auto ret = processInputFrame(pipeline);
			
			if (ret < 0) {
				return ret;
			}

			for (auto& downUnit : m_downUnit) {
				ret = downUnit.second->pipelineProcess(pipeline);
				if (ret < 0) {
					return ret;
				}
			}

			return DRR_OK;
		}

	public:
		std::map<std::string, std::shared_ptr<IDRBaseUnit>> m_downUnit;
		std::string m_uuid;
		DRUnitType m_unitType;
		std::weak_ptr<DRGraphContext> m_graphContext;
	};
}

#endif // !DR_BASE_UNIT
