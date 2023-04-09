#ifndef DRSDK_AUDIO_RENDER_UNIT
#define DRSDK_AUDIO_RENDER_UNIT

#include "DRBaseUnit.h"
#include "DRBaseAudioRender.h"

namespace drsdk {
	class DRAudioRenderUnit : public IDRBaseUnit {
	public:
		DRAudioRenderUnit(std::shared_ptr<DRGraphContext> graphContext);

		virtual ~DRAudioRenderUnit();

		DRResult init() override;

		DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;

		//DRResult postMessage(const DRMessage& msg) override;

		DRResult run() override;

		DRResult stop() override;

	private:
		DRResult createRender();

	private:
		std::shared_ptr<IDRBaseAudioRender> m_pRender = nullptr;
	};
}

#endif // DRSDK_AUDIO_RENDER_UNIT