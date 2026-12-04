#pragma once
#include "common.h"

class Node {
private:
    std::string name;
    std::string text;
    tm* created;
    bool directory, safe;

    Node* parent;
    std::vector<Node*> children;

public:
    Node(Node* parent, std::string name, bool directory, bool safe);

    std::string GetName() { return name; }
    std::string GetPath();
    std::string GetText() { return ((!this->directory) ? text : ""); }
    tm* GetCreated() { return created; }
    bool IsDirectory() { return directory; }
    bool IsProtected() { return safe; }
    Node* GetParent() { return parent; }
    std::vector<Node*> GetChildren() { return children; }

    void Rename(std::string newName);
    void AddChild(std::string name, bool directory);
    void DeleteChild(Node* child);

    void Write(std::string text);
    void Append(std::string text);
};

extern Node* current;
extern Node* Env;