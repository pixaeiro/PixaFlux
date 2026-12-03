#include "Engine/Node.h"

// C O N S T A N T   I M A G E   N O D E

class ConstantImageNode : public Node
{
public:

	ConstantImageNode(std::string name);
	~ConstantImageNode();
};

// M I X   I M A G E   N O D E

class MixImageNode : public Node
{
public:

	MixImageNode(std::string name);
	~MixImageNode();
};
