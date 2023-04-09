#ifndef DRSDK_MESSAGE_DEFINE_H
#define DRSDK_MESSAGE_DEFINE_H

#include <vector>

namespace drsdk {
	enum class DRMsgCbType{
		DRMsgCbType_None,
		DRMsgCbType_VideoDisplay,
		DRMsgCbType_VideoEof,


		DRMsgCbType_AudioPlay = 0x1000,
		DRMsgCbType_AudioFreq,

		DRMsgCbType_Max,
	};

	struct DRMsgBaseCbInfo {
		DRMsgCbType type = DRMsgCbType::DRMsgCbType_None;
	};

	struct DRMsgVideoDisplayCbInfo : public DRMsgBaseCbInfo {
		int64_t mediaTime = 0;
		DRMsgVideoDisplayCbInfo() {
			type = DRMsgCbType::DRMsgCbType_VideoDisplay;
		}
	};

	struct DRMsgAudioFreqCbInfo : public DRMsgBaseCbInfo{
		std::vector<double> fftData;
		DRMsgAudioFreqCbInfo() {
			type = DRMsgCbType::DRMsgCbType_AudioFreq;
		}
	};
}

#endif //DRSDK_MESSAGE_DEFINE_H