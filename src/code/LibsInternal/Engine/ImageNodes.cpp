#include "Engine/ImageNodes.h"

// C O N S T A N T   I M A G E   N O D E

ConstantImageNode::ConstantImageNode(std::string name)
	: Node(name)
{
	declareOutputSockets({ "output" });
}

ConstantImageNode::~ConstantImageNode()
{
}

// M I X   I M A G E   N O D E

MixImageNode::MixImageNode(std::string name)
	: Node(name)
{
	declareInputMultiSockets({ "input" });
	declareOutputSockets({ "output" });
}

MixImageNode::~MixImageNode()
{
}
