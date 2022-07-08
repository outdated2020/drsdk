#ifndef DRSDK_AUDIO_SAMPLE_H
#define DRSDK_AUDIO_SAMPLE_H

#include "DRBasicDef.h"

namespace drsdk
{
	struct DRAudioSampleData {
		uint8_t* data[8] = { 0 };
		int planeSize[8] = { 0 };
	};

	struct AudioSampleParam {
		DRAudioSampleFormat sampleFormat = DRAUDIO_SAMPLE_NONE;
		int channelNum = 0;
		int sampleNum = 0;
		int64_t mediaTime = 0; 
		int layout = 0;
	};

	class IDRAudioSample
	{
	public:
		IDRAudioSample(const AudioSampleParam& param) {};

		virtual ~IDRAudioSample() {};

		virtual DRResult getSampleData(DRAudioSampleData& data) = 0;

		virtual int64_t getMediaTime() const {
			return m_sampleParam.mediaTime;
		}

		virtual DRAudioSampleFormat getSampleFormat() const {
			return m_sampleParam.sampleFormat;
		}

		virtual int getSampleChannel() const {
			return m_sampleParam.channelNum;
		}

		virtual int getLayout() const {
			return m_sampleParam.layout;
		}

	private:
		AudioSampleParam m_sampleParam;

	};
}

#endif //DRSDK_AUDIO_SAMPLE_H