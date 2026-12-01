#include "CppUnitTest.h"
#include "CppUnitTestAssert.h"

#include "Engine/Node.h"
#include "Engine/ImageNodes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Engine
{
	TEST_CLASS(NodeHierarchy)
	{
	public:

		TEST_METHOD(AddChild)
		{
			std::unique_ptr<Node> project = std::make_unique<Node>("project");

			Node* child_1 = project->addChild(std::move(std::make_unique<Node>("child_1")));
			Node* child_2 = project->addChild(std::move(std::make_unique<Node>("child_2")));

			Assert::IsTrue(child_1 != nullptr);
			Assert::IsTrue(child_2 != nullptr);

			Assert::IsTrue(child_1->parent() == project.get());
			Assert::IsTrue(child_2->parent() == project.get());

			Assert::IsTrue(project->isChild(child_1));
			Assert::IsTrue(project->isChild(child_2));

			Assert::IsTrue(project->numChildren() == 2);

			Assert::IsTrue(project->children()[0] == child_1);
			Assert::IsTrue(project->children()[1] == child_2);
		}

		TEST_METHOD(RemoveChild)
		{
			std::unique_ptr<Node> project = std::make_unique<Node>("project");

			Node* child_1 = project->addChild(std::move(std::make_unique<Node>("child_1")));
			Node* child_2 = project->addChild(std::move(std::make_unique<Node>("child_2")));
			
			Assert::IsTrue(project->removeChild(child_1));
			Assert::IsTrue(project->removeChild(child_2));
		}
	};

	TEST_CLASS(NodeConnections)
	{
		TEST_METHOD(ConnectToOne)
		{
			std::unique_ptr<Node> project = std::make_unique<Node>("project");

			ConstantImageNode* constant = (ConstantImageNode*)project->addChild(std::move(std::make_unique<ConstantImageNode>("constant")));
			IoNode* io = (IoNode*)project->addChild(std::move(std::make_unique<IoNode>("io")));

			Assert::IsTrue(project->connect(constant, "output", io, "input"));

			Assert::IsTrue(io->inputConnectedNode("input") == constant);

			Assert::IsTrue(project->disconnect(constant, "output", io, "input"));
		}

		TEST_METHOD(ConnectToTwo)
		{
			std::unique_ptr<Node> project = std::make_unique<Node>("project");

			ConstantImageNode* constant = (ConstantImageNode*)project->addChild(std::move(std::make_unique<ConstantImageNode>("constant")));
			IoNode* io_a = (IoNode*)project->addChild(std::move(std::make_unique<IoNode>("io_a")));
			IoNode* io_b = (IoNode*)project->addChild(std::move(std::make_unique<IoNode>("io_b")));

			Assert::IsTrue(project->connect(constant, "output", io_a, "input"));
			Assert::IsTrue(project->connect(constant, "output", io_b, "input"));

			Assert::IsTrue(io_a->inputConnectedNode("input") == constant);
			Assert::IsTrue(io_b->inputConnectedNode("input") == constant);

			Assert::IsTrue(project->disconnect(constant, "output", io_a, "input"));
			Assert::IsTrue(project->disconnect(constant, "output", io_b, "input"));
		}
	};
}
