#include "../include/common.h"
#include "../include/input.h"
#include "../include/commands.h"
#include "../include/Node.h"

void ParseInput(std::string input) {
    std::vector<std::string> fields;
    std::string field;
    bool quotes = false;

    for (char i : input) {
        if (i == ' ' && !quotes) {
            if (field.empty()) { continue; }
            
            fields.push_back(field);
            field = "";
        } else if (i == '"') {
            quotes = !quotes;
        } else {
            field.push_back(i);
        }
    }

    if (!field.empty()) { fields.push_back(field); }

    if (fields[0] == "exit") { return; }

    if (!commands.contains(fields[0])) {
        std::cout << "'" << fields[0] << "' is not recognized as an internal or external command.\n";
        return;
    }

    commands[fields[0]](fields);
}

Node* ResolvePath(std::string input) {
    std::vector<std::string> items;
    std::string item;
    Node* last = current;
    size_t number = 0;
    int depth = 0;

    if (input.empty()) { return nullptr; }

    for (char i : input) {
        if (i == '\\') {
            items.push_back(item);
            item = "";
        } else {
            item.push_back(i);
        }
    }

    if (!item.empty()) { items.push_back(item); }

    if (items[0] == Env->GetName() + ':') {
        last = Env;
        depth++;
        number++;
    } else if (items[0] == "..") {
        last = current->GetParent();
        depth++;
        number++;
    }

    while (number < items.size()) {
        for (Node* child : last->GetChildren()) {
            if (child->GetName() != items[number]) { continue; }
            
            last = child;
            depth++;
            break;
        }

        if (depth != number + 1) {
            std::cout << "Invalid switch - \"" << items[number] << "\".\n";
            return nullptr;
        }
        number++;
    }

    return last;
}