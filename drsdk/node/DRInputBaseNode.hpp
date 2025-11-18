#ifndef DRSDK_INPUT_BASE_NODE_H
#define DRSDK_INPUT_BASE_NODE_H

#include "DRBaseNode.hpp"
#include "DRBaseVideoReader.h"

namespace drsdk {

class DRInputBaseNode : public DRBaseEffectNode {
public:
	virtual DRResult resetReader(std::shared_ptr<IDRBaseVideoReader> reader) = 0;
};

}


#endif //DRSDK_INPUT_BASE_NODE_H