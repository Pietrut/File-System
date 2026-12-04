#include "../include/common.h"
#include "../include/input.h"
#include "../include/commands.h"
#include "../include/Node.h"

Node* Env = new Node(nullptr, "VirtualEnv:", true, true);
Node* current = Env;

int main() {
    std::string input;

    RegisterCommands();

    std::cout << "File-System [v0.1.0]\n(c) Pietrut on GitHub. All rights reserved.\n"; 
    std::cout << "\n!Nothing here affects your real system!\n\n";

    while (input != "exit") {
        std::cout << current->GetPath() << ((current->GetName() == Env->GetName()) ? "\\" : "") << ">";
        std::getline(std::cin, input);

        ParseInput(input);

        std::cout << '\n';   
    }

    return 0;
}