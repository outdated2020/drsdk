#ifndef DR_BASE_UNIT
#define DR_BASE_UNIT

#include <map>
#include <memory>
#include <string>
#include "DRBasicDef.h"
#include "DRBasePipeline.h"
#include "DRMessage.h"


namespace drsdk {
	class DRBaseUnit
	{
	public:
		DRBaseUnit();
		~DRBaseUnit();

		DRResult init();

		DRResult processInputFrame();

		DRResult postMessage();

	private:
		std::map<std::string, std::shared_ptr<DRBaseUnit>> m_downUnit;
	};
}

#endif // !DR_BASE_UNIT
