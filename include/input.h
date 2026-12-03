#pragma once
#include "common.h"
#include "Node.h"

struct ResolvedPath {
    Node* parent;
    std::string name;
};

void ParseInput(std::string input);
ResolvedPath ResolvePath(std::string input);