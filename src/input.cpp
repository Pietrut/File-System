#include "../include/common.h"
#include "../include/input.h"
#include "../include/commands.h"
#include "../include/Node.h"

void ParseInput(std::string input) {
    std::vector<std::string> fields;
    std::string current;
    bool quotes = false;

    if (input == "exit") { return; }

    for (char i : input) {
        if (i == ' ' && !quotes) {
            fields.push_back(current);
            current = "";
        } else if (i == '"') {
            quotes = !quotes;
        } else {
            current.push_back(i);
        }
    }

    if (!current.empty()) { fields.push_back(current); }

    if (!commands.contains(fields[0])) {
        std::cout << "'" << fields[0] << "' is not recognized as an internal or external command.\n";
        return;
    }

    commands[fields[0]](fields);
}