#pragma once

#include <list>
#include <memory>
#include <string>
#include <vector>

// N O D E

class Node
{
public:

	class InputSingleSocket
	{
	public:
		std::string _name;
		std::pair<Node*, std::string> _connection;
	};

	class InputMultiSocket
	{
	public:
		std::string _name;
		std::list<std::pair<Node*, std::string>> _connections;
	};

	class OutputSocket
	{
	public:
		std::string _name;
		std::list<std::pair<Node*, std::string>> _connections;
	};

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

	// Inputs

	size_t numInputSockets() const;
	std::string inputSocket(size_t i) const;
	bool hasInputSocket(std::string in_socket) const;
	bool canSetInput(std::string in_socket) const;
	bool isInput(std::string in_socket, Node* out_node, std::string out_socket) const;
	bool setInput(std::string in_socket, Node* out_node, std::string out_socket);
	bool removeInput(std::string in_socket, Node* out_node, std::string out_socket);
	std::list<std::pair<Node*, std::string>> inputConnections(std::string in_socket) const;

	// Outputs

	size_t numOutputSockets() const;
	std::string outputSocket(size_t i) const;
	bool hasOutputSocket(std::string out_socket) const;
	bool addOutput(std::string out_socket, Node* in_node, std::string in_socket);
	bool removeOutput(std::string out_socket, Node* in_node, std::string in_socket);
	bool isOutput(std::string out_socket, Node* in_node, std::string in_socket);

	// Connections

	bool connect(Node* out_node, std::string out_socket, Node* in_node, std::string in_socket);
	bool disconnect(Node* out_node, std::string out_socket, Node* in_node, std::string in_socket);

protected:

	// Sockets

	bool declareInputSingleSockets(const std::vector<std::string>& sockets);
	bool declareInputMultiSockets(const std::vector<std::string>& sockets);
	bool declareOutputSockets(const std::vector<std::string>& sockets);

private:

	std::string _name;

	Node* _parent;
	std::list<std::unique_ptr<Node>> _children;

	std::vector<InputSingleSocket> _input_single_sockets;
	std::vector<InputMultiSocket> _input_multi_sockets;
	std::vector<OutputSocket> _output_sockets;
};

// I O   N O D E

class IoNode : public Node
{
public:

	IoNode(std::string name);
	~IoNode();
};
