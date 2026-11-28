#include "Engine/Node.h"

// N O D E

// Constructors

Node::Node(std::string name)
	: _name(name)
	, _parent(nullptr)
{
}

Node::~Node()
{
}

// Hierarchy

Node* Node::parent()
{
	return _parent;
}

Node* Node::addChild(std::unique_ptr<Node> node)
{
	if (node->parent() != nullptr)
	{
		return nullptr;
	}

	for (auto& _child : _children)
	{
		if (_child == node)
		{
			return nullptr;
		}
	}

	node->_parent = this;
	_children.push_back(std::move(node));

	return _children.back().get();
}

bool Node::isChild(Node* node)
{
	for (auto& _child : _children)
	{
		if (_child.get() == node)
		{
			return true;
		}
	}

	return false;
}

bool Node::removeChild(Node* node)
{
	for (std::list<std::unique_ptr<Node>>::iterator it = _children.begin(); it != _children.end(); ++it)
	{
		if ((*it).get() == node)
		{
			(*it)->_parent = nullptr;
			_children.erase(it);
			return true;
		}
	}

	return false;
}

std::vector<Node*> Node::children() const
{
	std::vector<Node*> children;

	for (auto& _child : _children)
	{
		children.push_back(_child.get());
	}

	return children;
}

size_t Node::numChildren()
{
	return _children.size();
}

Node* Node::child(std::string name)
{
	for (auto& _child : _children)
	{
		if (_child->_name == name)
		{
			return _child.get();
		}
	}

	return nullptr;
}
