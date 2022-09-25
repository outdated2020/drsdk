#ifndef DRSDK_FFMPEG_AUDIO_SAMPLE
#define DRSDK_FFMPEG_AUDIO_SAMPLE

#include "DRBaseAudioSample.h"

extern "C" {
#include "libavformat/avformat.h"
}

namespace drsdk {
	class DRFFMpegAudioSamples : public IDRAudioSample 
	{
	public:
		DRFFMpegAudioSamples();

		DRFFMpegAudioSamples(const AudioSampleParam& param);

		~DRFFMpegAudioSamples();

		DRResult getSampleData(DRAudioSampleData& data) override;

		int64_t getMediaTime() const override;

		DRAudioSampleFormat getSampleFormat() const override;

		int getSampleChannel() const override;

		int getLayout() const override;

		int64_t getSampleNum() const override;

		void refFFMpegSample(AVFrame* ffSample);

		int getSampleRate() const override;

	private:
		AVFrame* m_pFFmpegFrame = nullptr;
	};
}

#endif //DRSDK_FFMPEG_AUDIO_SAMPLE