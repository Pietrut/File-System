#pragma once
#include "common.h"

class Node {
private:
    std::string name;
    bool isDirectory;

    Node* parent;
    std::vector<Node*> children;

public:
    Node(Node* parent, std::string name, bool isDirectory);

    std::string GetName() { return name; }
    bool Directory() { return isDirectory; }
    Node* GetParent() { return parent; }
    std::vector<Node*> GetChildren() { return children; }

    void Rename(std::string newName);
    void AddChild(std::string name, bool isDirectory);
    void DeleteChild(std::vector<Node*>::iterator it);
};

extern Node* current;
extern Node* Env;