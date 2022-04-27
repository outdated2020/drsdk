#ifndef DR_MESSAGE
#define DR_MESSAGE

#include <string>
#include <vector>
#include <any>

enum DRPipelineFlag {
	DRPIPELINE_FLAG_PLAY = 0X00,
	DRPIPELINE_FLAG_SEEK = 0X01,
	DRPIPELINE_FLAG_EOF = 0x02,
};

enum DRMessageType {
	DR_MSG_INFO,
	DR_MSG_ERROR,
	DR_MSG_NOTIFY,
};

struct DRMessage {
	DRMessageType type;
	std::string title;
	std::vector<int64_t> intParam;
	std::vector<float> floatParam;
	std::vector<std::string> stringParam;
	std::any argAny;
};

#endif // !DR_MESSAGE
