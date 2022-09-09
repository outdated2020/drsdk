#ifndef DRSDK_AUDIO_STREAM_READER
#define DRSDK_AUDIO_STREAM_READER

#include "DRBaseAudioReader.h"
#include "DRBaseDemuxer.h"
#include "DRBaseAudioDecoder.h"

namespace drsdk {
	class DRAudioStreamReader : public IDRBaseAudioReader {
	public:
		DRAudioStreamReader();

		virtual ~DRAudioStreamReader();

		// Í¨¹ý IDRBaseAudioReader ¼Ì³Ð
		virtual DRResult open(const std::string& url) override;

		virtual DRResult getNextSample(std::shared_ptr<IDRAudioSample>& sample) override;

		virtual DRResult getSeekSample(int64_t timestamp, std::shared_ptr<IDRAudioSample>& sample) override;

	private:
		std::shared_ptr<IDRAudioSample> decodeOnSample();

		bool getOrCreateDecoder();

	private:
		std::shared_ptr<IDRBaseDemuxer> m_pDemuxer = nullptr;
		std::shared_ptr<IDRBaseAudioDecoder> m_pDecoder = nullptr;
	};
}

#endif //DRSDK_AUDIO_STREAM_READER