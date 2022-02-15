#ifndef DR_MESSAGE
#define DR_MESSAGE

#include <string>
#include <vector>

struct DRMessage {
	std::string what;
	std::vector<int64_t> intParam;
	std::vector<float> floatParam;
	std::vector<std::string> stringParam;
	std::vector<void*> pointerParam;
};

#endif // !DR_MESSAGE
