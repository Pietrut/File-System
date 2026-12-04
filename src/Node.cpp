#include "../include/Node.h"

Node::Node(Node* parent, std::string name, bool directory, bool safe) {
    time_t timestamp = time(NULL);

    this->parent = parent;
    this->name = name;
    this->directory = directory;
    this->safe = safe;
    this->created = localtime(&timestamp);
};

std::string Node::GetPath() {
    Node* parent = this->parent;
    std::string path = this->name;

    while (parent) {
        path = parent->GetName() + '\\' + path;
        parent = parent->GetParent();
    }
    
    return path;
}

void Node::Rename(std::string newName) {
    if (this->safe) { return; }

    name = newName;
}

void Node::AddChild(std::string name, bool directory) {
    if (!this->directory) { return; }

    children.push_back(new Node(this, name, directory, false));
}

void Node::DeleteChild(Node* child) {
    if (!this->directory) { return; }

    for (size_t i = 0; i < children.size(); i++) {
        if (children[i] != child) { continue; }

        if (child->IsDirectory()) {
            for (Node* grandChild : children[i]->GetChildren()) {
                children[i]->DeleteChild(grandChild);
            }   
        }

        delete children[i];
        children.erase(children.begin() + i);
        return;
    }
}

void Node::Write(std::string text) {
    if (this->directory) { return; }
    this->text = text;
}

void Node::Append(std::string text) {
    if (this->directory) { return; }
    this->text = this->text + text;
}