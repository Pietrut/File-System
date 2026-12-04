#pragma once
#include "Node.h"
#include "common.h"

using Command = std::function<void(std::vector<std::string>&)>;
extern std::unordered_map<std::string, Command> commands;
void RegisterCommands();