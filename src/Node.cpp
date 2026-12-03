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

void Node::DeleteChild(Node* child) {
    if (!this->isDirectory) { return; }

    for (size_t i = 0; i < children.size(); i++) {
        if (children[i] != child) { continue; }

        if (child->Directory()) {
            for (Node* grandChild : children[i]->GetChildren()) {
                children[i]->DeleteChild(grandChild);
            }   
        }

        delete children[i];
        children.erase(children.begin() + i);
        return;
    }
}