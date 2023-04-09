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

#endif // !DR_MESSAGE
