#pragma once

#include <list>
#include <memory>
#include <string>
#include <vector>

// N O D E

class Node
{
public:

	// Constructors

	Node(std::string name);
	virtual ~Node();

	// Naming

	void setName(std::string name) { _name = name; }
	std::string name() const { return _name; }

	// Hierarchy

	Node* parent();
	Node* addChild(std::unique_ptr<Node> node);
	bool removeChild(Node* node);
	bool isChild(Node* node);
	std::vector<Node*> children() const;
	size_t numChildren();
	Node* child(std::string name);

private:

	std::string _name;

	Node* _parent;
	std::list<std::unique_ptr<Node>> _children;
};
