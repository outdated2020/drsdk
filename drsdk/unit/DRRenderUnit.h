#ifndef DRSDK_RENDER_UNIT_H
#define DRSDK_RENDER_UNIT_H

#include "DRBaseUnit.h"
#include "DRBaseVideoRender.h"

namespace drsdk
{
	class DRRenderUnit : public IDRBaseUnit
	{
	public:
		DRRenderUnit();
		~DRRenderUnit();
		// Í¨¹ý IDRBaseUnit ¼Ì³Ð
		virtual DRResult init() override;
		virtual DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;
		virtual DRResult postMessage(const DRMessage& msg) override;
		virtual DRResult run() override;
		virtual DRResult stop() override;
	private:
		std::shared_ptr<IDRBaseVideoRender> m_pRender;
		std::shared_ptr<IDRBaseVideoRender> m_pDisplayRender;

		int64_t m_lastFrameReadyTime = -1;
		int64_t m_lastFrameRenderTime = -1;
		int64_t m_lastFrameDisplayTime = -1;
		int64_t m_lastFrameMediaTime = -1;
	};
}

#endif //DRSDK_RENDER_UNIT_H
