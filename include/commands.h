#pragma once
#include "Node.h"
#include "common.h"

using Command = std::function<void(std::vector<std::string>&)>;
extern std::unordered_map<std::string, Command> commands;
void RegisterCommands();

void CommandCd(std::vector<std::string>& params);
void CommandDir(std::vector<std::string>& params);
void CommandMkdir(std::vector<std::string>& params);
void CommandRmdir(std::vector<std::string>& params);