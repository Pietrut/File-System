#include "../include/Node.h"

Node::Node(Node* parent, std::string name, bool isDirectory) {
    this->parent = parent;
    this->name = name;
    this->isDirectory = isDirectory;
};

void Node::Rename(std::string newName) { name = newName; }

void Node::AddChild(std::string name, bool isDirectory) {
    if (!this->isDirectory) { return; }

    children.push_back(new Node(this, name, isDirectory));
}

void Node::DeleteChild(std::vector<Node *>::iterator it) {
    if (!this->isDirectory) { return; }

    children.erase(it);
    delete *it;
}