#include "DRAudioFreqCalcUnit.h"
#include "DRAudioPipeline.h"
#include "DRUtils.h"
#include "DRMsgDef.h"
#include "tracy/Tracy.hpp"
extern "C" {
#include "libavutil/opt.h"
}

constexpr int FFT_NUMBER = 4096;

namespace drsdk {
	DRAudioFreqCalcUnit::DRAudioFreqCalcUnit(std::shared_ptr<DRGraphContext> graphContext)
		:IDRBaseUnit(graphContext)
	{
	}

	DRResult DRAudioFreqCalcUnit::init()
	{
		m_bufferQueue = std::make_shared<DRAudioBufferQueue>(1024 * 1024, DRAudioSampleFormat::DRAUDIO_SAMPLE_DBL, 1);

		m_fftInBuffer = std::shared_ptr<double>(fftw_alloc_real(FFT_NUMBER), [](double* buffer) {
			fftw_free(buffer);
			});

		m_fftOutBuffer = fftw_alloc_complex(FFT_NUMBER);
		
		m_fftPlan = fftw_plan_dft_r2c_1d(FFT_NUMBER, m_fftInBuffer.get(), m_fftOutBuffer, FFTW_ESTIMATE);

		return DRR_OK;
	}

	DRResult DRAudioFreqCalcUnit::processInputFrame(std::shared_ptr<IDRBasePipeline> pipeline)
	{
		ZoneScopedN("audioFreq");

		auto audioPipeline = std::dynamic_pointer_cast<DRAudioPipeline>(pipeline);
		auto& srcSample = audioPipeline->sample;
		if (!m_pSwrCtx) {
			AVChannelLayout src_ch_layout = AV_CHANNEL_LAYOUT_STEREO, dst_ch_layout = AV_CHANNEL_LAYOUT_SURROUND;
			m_pSwrCtx = swr_alloc();
			av_opt_set_chlayout(m_pSwrCtx, "in_chlayout", &src_ch_layout, 0);
			av_opt_set_int(m_pSwrCtx, "in_sample_rate", audioPipeline->sample->getSampleRate(), 0);
			av_opt_set_sample_fmt(m_pSwrCtx, "in_sample_fmt", convertFromDRAudioSampleFmt(audioPipeline->sample->getSampleFormat()), 0);

			av_opt_set_chlayout(m_pSwrCtx, "out_chlayout", &src_ch_layout, 0);
			av_opt_set_int(m_pSwrCtx, "out_sample_rate", 48000, 0);
			av_opt_set_sample_fmt(m_pSwrCtx, "out_sample_fmt", AV_SAMPLE_FMT_DBL, 0);

			auto ret = swr_init(m_pSwrCtx);
			DR_ASSERT(ret >= 0);
		}

		int sampleNum = av_rescale_rnd(swr_get_delay(m_pSwrCtx, srcSample->getSampleRate()) + srcSample->getSampleNum(), 48000, srcSample->getSampleRate(), AV_ROUND_UP);
		auto dstSample = audioPipeline->pcontext->getAudioSampleAllocater()->allocAudioSampleBuffer(DRAUDIO_SAMPLE_DBL, 1, 48000, sampleNum, nullptr);

		DRAudioSampleData srcSampleData, dstSampleData;
		srcSample->getSampleData(srcSampleData);
		dstSample->getSampleData(dstSampleData);

		auto ret = swr_convert(m_pSwrCtx, dstSampleData.data, sampleNum, const_cast<const uint8_t**>(srcSampleData.data), srcSample->getSampleNum());
		DR_ASSERT(ret >= 0);

		m_bufferQueue->enqueueBuffer((const void**)(dstSampleData.data), ret);

		if (m_bufferQueue->getEnqueueSampleNum() > FFT_NUMBER) {
			auto buffer = m_fftInBuffer.get();
			m_bufferQueue->deququeBuffer(reinterpret_cast<void**>(&buffer), FFT_NUMBER);

			fftw_execute(m_fftPlan);

			auto freqMsg = std::make_shared<DRMsgAudioFreqCbInfo>();
			freqMsg->fftData.resize(FFT_NUMBER / 2);

			for (int i = 0; i < FFT_NUMBER / 2; ++i) {
				freqMsg->fftData[i] = 20 * std::log(2 * std::sqrt(std::pow(m_fftOutBuffer[i][0], 2) + std::pow(m_fftOutBuffer[i][1], 2)));
			}

			if (auto context = m_graphContext.lock()) {
				context->postMessage(DR_MSG_INFO, freqMsg);
			}
		}

		return DRR_OK;
	}

	DRResult DRAudioFreqCalcUnit::run()
	{
		return DRR_OK;
	}

	DRResult DRAudioFreqCalcUnit::stop()
	{
		if (m_fftOutBuffer) {
			fftw_free(m_fftOutBuffer);
			m_fftOutBuffer = nullptr;
		}

		if (m_fftPlan) {
			fftw_destroy_plan(m_fftPlan);
			m_fftPlan = nullptr;
		}

		return DRR_OK;
	}

}