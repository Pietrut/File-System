#include "../include/common.h"
#include "../include/input.h"
#include "../include/commands.h"
#include "../include/Node.h"

std::unordered_map<std::string, Command> commands;

void CommandCd(std::vector<std::string>& params) {
    Node* last;

    if (params.size() != 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    last = ResolvePath(params[1]);
    if (last) { current = last; }
}

void CommandDir(std::vector<std::string>& params) {
    for (Node* child : current->GetChildren()) {
        if (child->Directory()) {
            std::cout << "    <DIR>    ";
        } else {
            std::cout << "             ";
        }

        std::cout << child->GetName() << '\n';
    }
}

void CommandMkdir(std::vector<std::string>& params) {
    std::string name;

    if (params.size() < 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    for (Node* child : current->GetChildren()) {
        if (child->GetName() != params[1]) { continue; }

        std::cout << "File already exists with this name!\n";
        return;
    }

    current->AddChild(params[1], true);
}

void CommandRmdir(std::vector<std::string>& params) {
    std::string name = "";
    bool subFiles = false, safe = true;

    if (params.size() < 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    for (int i = 1; i < params.size(); i++) {
        if (params[i] == "/s") { subFiles = true; }
        else if (params[i] == "/a") { safe = false; }
        else { name = params[i]; }
    }

    if (name == "") {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    for (auto it = current->GetChildren().begin(); it != current->GetChildren().end(); it++) {
        Node* child = *it;

        if (child->GetName() != name) { continue; }

        if (safe && !child->GetChildren().empty()) {
            std::cout << name << ", Are you sure (Y/N)? ";

            std::string input;
            std::getline(std::cin, input);

            if (input.empty() || (input[0] != 'y' && input[0] != 'Y')) { return; }
        }

        current->DeleteChild(it);

        return;
    }

    std::cout << name << " was not found.\n";
}

void RegisterCommands() {
    commands["cd"] = CommandCd;
    commands["dir"] = CommandDir;
    commands["mkdir"] = CommandMkdir;
    commands["md"] = CommandMkdir;
    commands["rmdir"] = CommandRmdir;
    commands["rd"] = CommandRmdir;
}