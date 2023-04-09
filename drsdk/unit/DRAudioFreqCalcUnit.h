#ifndef DRSDK_AUDIO_FREQ_CALC_UNIT
#define DRSDK_AUDIO_FREQ_CALC_UNIT

#include "DRBaseUnit.h"
#include "DRBufferQueue.h"
#include "fftw3.h"
#include <memory>
extern "C" {
#include "libswresample/swresample.h"
}

namespace drsdk {
	class DRAudioFreqCalcUnit : public IDRBaseUnit {
	public:
		DRAudioFreqCalcUnit(std::shared_ptr<DRGraphContext> graphContext);

		virtual DRResult init() override;

		virtual DRResult processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline) override;

		virtual DRResult run() override;

		virtual DRResult stop() override;

	private:
		std::shared_ptr<DRAudioBufferQueue> m_bufferQueue;
		SwrContext* m_pSwrCtx = nullptr;
		fftw_complex* m_fftOutBuffer = nullptr;
		std::shared_ptr<double> m_fftInBuffer;
		fftw_plan m_fftPlan = nullptr;
	};
}

#endif //DRSDK_AUDIO_FREQ_CALC_UNIT