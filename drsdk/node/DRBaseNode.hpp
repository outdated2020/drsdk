#ifndef DRSDK_BASE_NODE_H
#define DRSDK_BASE_NODE_H

#include "DRBaseVideoFrame.h"

#include <map>

namespace drsdk {
	class DRBaseEffectNode {
	public:
		enum class DREffectNodeInputPortType {
			DREffectNodeInputPortType_Source,
			DREffectNodeInputPortType_BackGround,
			DREffectNodeInputPortType_ForeGround,
			DREffectNodeInputPortType_Mask,
		};

		enum class DREffectNodeOutputPortType {
			DREffectNodeOutputPortType_Destination,
			DREffectNodeOutputPortType_Mask,
		};

		enum class DREffectNodeType {
			DREffectNodeType_Node,
			DREffectNodeType_MediaIn,
			DREffectNodeType_MediaOut,
			DREffectNodeType_Mask,
			DREffectNodeType_Merge,
			DREffectNodeType_Effect,
		};

		struct DREffectNodeInputPortInfo {
			DREffectNodeInputPortType portType;
			std::string portName;
			std::weak_ptr<DRBaseEffectNode> connectNode;
			std::string connectPortName;
		};

	public:
		DRBaseEffectNode();

		virtual ~DRBaseEffectNode();

		virtual void setParam(const std::map<std::string, std::any> params);

		virtual DRResult getOutputFrame(std::shared_ptr<IDRVideoFrame>& frame) = 0;

		virtual std::string desc() = 0;

	protected:
		DREffectNodeType m_nodeType = DREffectNodeType::DREffectNodeType_Node;

	};

}

#endif // !DRSDK_BASE_NODE_H