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

// Sockets

bool Node::declareInputSingleSockets(const std::vector<std::string>& sockets)
{
	for (size_t i = 0; i < sockets.size(); ++i)
	{
		for (size_t j = i + 1; j < sockets.size(); ++j)
		{
			if (sockets[i] == sockets[j])
			{
				return false;
			}
		}
	}

	for (auto socket : sockets)
	{
		InputSingleSocket s;
		s._name = socket;
		_input_single_sockets.push_back(s);
	}

	return true;
}

bool Node::declareInputMultiSockets(const std::vector<std::string>& sockets)
{
	for (size_t i = 0; i < sockets.size(); ++i)
	{
		for (size_t j = i + 1; j < sockets.size(); ++j)
		{
			if (sockets[i] == sockets[j])
			{
				return false;
			}
		}
	}

	for (auto name : sockets)
	{
		InputMultiSocket s;
		s._name = name;
		_input_multi_sockets.push_back(s);
	}

	return true;
}

bool Node::declareOutputSockets(const std::vector<std::string>& sockets)
{
	for (size_t i = 0; i < sockets.size(); ++i)
	{
		for (size_t j = i + 1; j < sockets.size(); ++j)
		{
			if (sockets[i] == sockets[j])
			{
				return false;
			}
		}
	}

	for (auto socket : sockets)
	{
		OutputSocket s;
		s._name = socket;
		_output_sockets.push_back(s);
	}

	return true;
}

// Inputs

size_t Node::numInputSockets() const
{
	return _input_single_sockets.size() + _input_multi_sockets.size();
}

std::string Node::inputSocket(size_t i) const
{
	if (i < _input_single_sockets.size())
	{
		return _input_single_sockets[i]._name;
	}

	i -= _input_single_sockets.size();

	if (i < _input_multi_sockets.size())
	{
		return _input_multi_sockets[i]._name;
	}

	return std::string();
}

bool Node::hasInputSocket(std::string in_socket) const
{
	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket)
		{
			return true;
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			return true;
		}
	}

	return false;
}

bool Node::isInput(std::string in_socket, Node* out_node, std::string out_socket) const
{
	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket)
		{
			if (_input_single_sockets[i]._connection.first == out_node && _input_single_sockets[i]._connection.second == out_socket)
			{
				return true;
			}
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			for (auto output : _input_multi_sockets[i]._connections)
			{
				if (output.first == out_node && output.second == out_socket)
				{
					return true;
				}
			}
		}
	}

	return false;
}

bool Node::canSetInput(std::string in_socket) const
{
	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket)
		{
			if (_input_single_sockets[i]._connection.first == nullptr)
			{
				return true;
			}
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			return true;
		}
	}

	return false;
}

bool Node::setInput(std::string in_socket, Node* out_node, std::string out_socket)
{
	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket && _input_single_sockets[i]._connection.first == nullptr)
		{
			_input_single_sockets[i]._connection.first = out_node;
			_input_single_sockets[i]._connection.second = out_socket;
			return true;
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			_input_multi_sockets[i]._connections.push_back({ out_node , out_socket });
			return true;
		}
	}

	return false;
}

bool Node::removeInput(std::string in_socket, Node* out_node, std::string out_socket)
{
	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket)
		{
			if (_input_single_sockets[i]._connection.first == out_node && _input_single_sockets[i]._connection.second == out_socket)
			{
				_input_single_sockets[i]._connection.first = nullptr;
				_input_single_sockets[i]._connection.second = std::string();
			}

			return true;
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			for (std::list<std::pair<Node*, std::string>>::iterator it = _input_multi_sockets[i]._connections.begin(); it != _input_multi_sockets[i]._connections.end(); ++it)
			{
				if (it->first == out_node && it->second == out_socket)
				{
					_input_multi_sockets[i]._connections.erase(it);
					return true;
				}
			}
		}
	}

	return false;
}

std::list<std::pair<Node*, std::string>> Node::inputConnections(std::string in_socket) const
{
	std::list<std::pair<Node*, std::string>> connections;

	for (size_t i = 0; i < _input_single_sockets.size(); ++i)
	{
		if (_input_single_sockets[i]._name == in_socket)
		{
			if (_input_single_sockets[i]._connection.first != nullptr)
			{
				connections.push_back({ _input_single_sockets[i]._connection.first, _input_single_sockets[i]._connection.second });
			}
		}
	}

	for (size_t i = 0; i < _input_multi_sockets.size(); ++i)
	{
		if (_input_multi_sockets[i]._name == in_socket)
		{
			for (auto connection : _input_multi_sockets[i]._connections)
			{
				connections.push_back(connection);
			}
		}
	}

	return connections;
}

// Outputs

size_t Node::numOutputSockets() const
{
	return _output_sockets.size();
}

std::string Node::outputSocket(size_t i) const
{
	if (i < _output_sockets.size())
	{
		return _output_sockets[i]._name;
	}

	return std::string();
}

bool Node::hasOutputSocket(std::string out_socket) const
{
	for (size_t i = 0; i < _output_sockets.size(); ++i)
	{
		if (_output_sockets[i]._name == out_socket)
		{
			return true;
		}
	}

	return false;
}

bool Node::addOutput(std::string out_socket, Node* in_node, std::string in_socket)
{
	for (size_t i = 0; i < _output_sockets.size(); ++i)
	{
		if (_output_sockets[i]._name == out_socket)
		{
			for (auto _connection : _output_sockets[i]._connections)
			{
				if (_connection.first == in_node)
				{
					return false;
				}
			}
		}
	}

	for (size_t i = 0; i < _output_sockets.size(); ++i)
	{
		if (_output_sockets[i]._name == out_socket)
		{
			_output_sockets[i]._connections.push_back({ in_node, in_socket });
		}
	}

	return true;
}

bool Node::removeOutput(std::string out_socket, Node* in_node, std::string in_socket)
{
	for (size_t i = 0; i < _output_sockets.size(); ++i)
	{
		if (_output_sockets[i]._name == out_socket)
		{
			for (auto it = _output_sockets[i]._connections.begin(); it != _output_sockets[i]._connections.end(); ++it)
			{
				if (it->first == in_node && it->second == in_socket)
				{
					_output_sockets[i]._connections.erase(it);
					return true;
				}
			}
		}
	}

	return false;
}

bool Node::isOutput(std::string out_socket, Node* in_node, std::string in_socket)
{
	for (size_t i = 0; i < _output_sockets.size(); ++i)
	{
		if (_output_sockets[i]._name == out_socket)
		{
			for (auto it = _output_sockets[i]._connections.begin(); it != _output_sockets[i]._connections.end(); ++it)
			{
				if (it->first == in_node && it->second == in_socket)
				{
					return true;
				}
			}
		}
	}

	return false;
}

// Connections

bool Node::connect(Node* out_node, std::string out_socket, Node* in_node, std::string in_socket)
{
	if (out_node == nullptr || in_node == nullptr)
	{
		return false;
	}

	if (!isChild(out_node))
	{
		return false;
	}

	if (!out_node->hasOutputSocket(out_socket))
	{
		return false;
	}

	if (!out_node->isOutput(out_socket, in_node, in_socket))
	{
		if (!isChild(in_node) || !in_node->hasInputSocket(in_socket))
		{
			return false;
		}

		if (in_node->canSetInput(in_socket))
		{
			out_node->addOutput(out_socket, in_node, in_socket);
			in_node->setInput(in_socket, out_node, out_socket);
			return true;
		}
	}

	return false;
}

bool Node::disconnect(Node* out_node, std::string out_socket, Node* in_node, std::string in_socket)
{
	if (out_node == nullptr || in_node == nullptr)
	{
		return false;
	}

	if (!isChild(out_node))
	{
		return false;
	}

	if (!out_node->hasOutputSocket(out_socket))
	{
		return false;
	}

	if (out_node->isOutput(out_socket, in_node, in_socket))
	{
		if (!isChild(in_node) || !in_node->hasInputSocket(in_socket))
		{
			return false;
		}

		if (in_node->isInput(in_socket, out_node, out_socket))
		{
			out_node->removeOutput(out_socket, in_node, in_socket);
			in_node->removeInput(in_socket, out_node, out_socket);
			return true;
		}
	}

	return false;
}

// I O   N O D E

IoNode::IoNode(std::string name)
	: Node(name)
{
	declareInputSingleSockets({ "input" });
	declareOutputSockets({ "output" });
}

IoNode::~IoNode()
{
}
