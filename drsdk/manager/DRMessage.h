#ifndef DR_MESSAGE
#define DR_MESSAGE

#include <string>
#include <vector>
#include <any>

struct DRMessage {
	std::string what;
	std::vector<int64_t> intParam;
	std::vector<float> floatParam;
	std::vector<std::string> stringParam;
	std::vector<void*> pointerParam;
	std::any argAny;
};

enum DRPipelineFlag {
	DRPIPELINE_FLAG_PLAY = 0X00,
	DRPIPELINE_FLAG_SEEK = 0X01,
	DRPIPELINE_FLAG_EOF = 0x02,
};

#endif // !DR_MESSAGE
