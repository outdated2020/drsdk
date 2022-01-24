#ifndef DR_BASE_UNIT
#define DR_BASE_UNIT

#include <map>
#include <memory>
#include "DRBasicDef.h"
#include "DRBasePipeline.h"


namespace drsdk {
	class DRBaseUnit
	{
	public:
		DRBaseUnit();
		~DRBaseUnit();

		DRResult processInputFrame();
	private:

	};
}

#endif // !DR_BASE_UNIT
