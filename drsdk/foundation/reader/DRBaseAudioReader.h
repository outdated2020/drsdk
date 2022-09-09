#ifndef DRSDK_BASE_AUDIO_READER_H
#define DRSDK_BASE_AUDIO_READER_H

#include "DRBasicDef.h"
#include "DRBaseAudioSample.h"
#include <memory>
#include <string>

namespace drsdk
{
	class IDRBaseAudioReader
	{
	public:
		IDRBaseAudioReader() {};
		virtual ~IDRBaseAudioReader() {};

		virtual DRResult open(const std::string& url) = 0;

		virtual DRResult getNextSample(std::shared_ptr<IDRAudioSample>& sample) = 0;

		virtual DRResult getSeekSample(int64_t timestamp, std::shared_ptr<IDRAudioSample>& sample) = 0;
	};
}

#endif // DRSDK_BASE_AUDIO_READER_H