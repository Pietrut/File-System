#include "../include/common.h"
#include "../include/input.h"
#include "../include/commands.h"
#include "../include/Node.h"

std::unordered_map<std::string, Command> commands;

void CommandCd(std::vector<std::string>& params) {
    Node* target = nullptr;

    if (params.size() != 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    if (params[1] == ".." && current->GetParent()) {
        current = current->GetParent(); 
        return;
    }

    ResolvedPath resolved = ResolvePath(params[1]);

    if (!resolved.parent) { return; }

    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() == resolved.name && child->IsDirectory()) {
            target = child;
            break;
        }
    }

    if (!target) {
        std::cout << "Directory not found.\n";
        return;
    }

    current = target;
}

void CommandDir(std::vector<std::string>& params) {
    char dateTime[50];

    for (Node* child : current->GetChildren()) {
        strftime(dateTime, 50, "%d.%m.%y %H:%M", child->GetCreated());

        std::cout << dateTime << "    " << ((child->IsDirectory()) ? "<DIR>" : "") << "    ";

        std::cout << child->GetName() << '\n';
    }
}

void CommandMkdir(std::vector<std::string>& params) {
    if (params.size() < 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    ResolvedPath resolved = ResolvePath(params[1]);

    if (!resolved.parent) { return; }

    // Check if the name already exists
    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() == resolved.name) {
            std::cout << "File already exists with this name.\n";
            return;
        }
    }

    resolved.parent->AddChild(resolved.name, true);
}

void CommandRmdir(std::vector<std::string>& params) {
    Node* target = nullptr;
    std::string name, input;
    bool subFiles = false, safe = true;

    if (params.size() < 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    for (size_t i = 1; i < params.size(); i++) {
        if (params[i] == "/s") {
            subFiles = true;
        } else if (params[i] == "/a") {
            safe = false;
        } else if (name.empty()) {
            name = params[i];
        } else {
            std::cout << "The syntax of the command is incorrect.\n";
            return;
        }
    }

    if (name.empty()) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    ResolvedPath resolved = ResolvePath(name);

    if (!resolved.parent) { return; }

    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() == resolved.name) {
            target = child;
            break;
        }
    }

    if (!target) {
        std::cout << resolved.name << " was not found.\n";
        return;
    }

    if (!target->IsDirectory()) {
        std::cout << resolved.name << " is not a directory.\n";
        return;
    }

    if (!target->GetChildren().empty()) {
        if (!subFiles) {
            std::cout << "The directory is not empty.\n";
            return;
        }

        if (safe) {
            while (input.empty()) {
                std::cout << resolved.name << ", Are you sure (Y/N)? ";
                std::getline(std::cin, input);

                if (!input.empty() && input[0] != 'y' && input[0] != 'Y') {
                    return;
                }
            }
        }
    }

    resolved.parent->DeleteChild(target);
}

void CommandRen(std::vector<std::string>& params) {
    if (params.size() != 3) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    ResolvedPath resolved = ResolvePath(params[1]);

    if (!resolved.parent) { return; }

    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() == params[2]) {
            std::cout << "File already exists with this name.\n";
            return;
        }

        if (child->GetName() == resolved.name) {
            child->Rename(params[2]);
            return;
        }
    }
}

void CommandEcho(std::vector<std::string>& params) {
    std::string text, operation;
    Node* target = nullptr;

    if (params.size() < 3) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    for (size_t i = 1; i < params.size(); i++) {
        if (i == params.size() - 1) {
            std::cout << "The syntax of the command is incorrect.\n";
            return;
        }

        if (params[i] == ">") {
            operation = "Write";
            break;
        } else if (params[i] == ">>") {
            operation = "Append";
            break;
        }

        text = text + params[i] + ' ';
    }

    ResolvedPath resolved = ResolvePath(params.back());

    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() != resolved.name) { continue; }
        target = child;
        break;
    } 

    if (target == nullptr) {
        resolved.parent->AddChild(resolved.name, false);
        target = resolved.parent->GetChildren().back();
    }

    if (operation == "Write") {
        target->Write(text);
    } else {
        target->Append(text);
    }
}

void CommandType(std::vector<std::string>& params) {
    if (params.size() != 2) {
        std::cout << "The syntax of the command is incorrect.\n";
        return;
    }

    ResolvedPath resolved = ResolvePath(params[1]);

    for (Node* child : resolved.parent->GetChildren()) {
        if (child->GetName() != resolved.name) { continue; }
        
        if (child->IsDirectory()) {
            std::cout << "Access is denied.\n";
            return;
        }

        std::cout << child->GetText() << '\n';

        break;
    } 
}

void RegisterCommands() {
    commands["cd"] = CommandCd;
    commands["dir"] = CommandDir;
    commands["mkdir"] = CommandMkdir;
    commands["md"] = CommandMkdir;
    commands["rmdir"] = CommandRmdir;
    commands["rd"] = CommandRmdir;
    commands["ren"] = CommandRen;
    commands["echo"] = CommandEcho;
    commands["type"] = CommandType;
}