#ifndef DRSDK_AUDIO_SAMPLE_H
#define DRSDK_AUDIO_SAMPLE_H

#include "DRBasicDef.h"
#include "DRDecoderBasicDef.h"
#include <stdint.h>

namespace drsdk
{
	struct DRAudioSampleData {
		unsigned char* data[8] = { 0 };
		int planeSize[8] = { 0 };

		void reset() {
			for (int i = 0; i < 8; i++) {
				data[i] = nullptr;
				planeSize[i] = 0;
			}

		}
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
		IDRAudioSample(const AudioSampleParam& param) {
			init(param);
		};

		IDRAudioSample() {};

		void init(const AudioSampleParam& param) {
			m_sampleParam = param;
		}

		virtual ~IDRAudioSample() {};

		virtual DRResult getSampleData(DRAudioSampleData& data) = 0;


		virtual DRAudioSampleFormat getSampleFormat() const {
			return m_sampleParam.sampleFormat;
		}

		virtual int getSampleChannel() const {
			return m_sampleParam.channelNum;
		}

		virtual int getLayout() const {
			return m_sampleParam.layout;
		}

		virtual int64_t getMediaTime() const {
			return m_sampleParam.mediaTime;
		}

		virtual int64_t getSampleNum() const {
			return m_sampleParam.sampleNum;
		}

		virtual int getSampleRate() const {
			return 0;
		}

	private:
		//TODO: convert sub class
		AudioSampleParam m_sampleParam;

	};
}

#endif //DRSDK_AUDIO_SAMPLE_H