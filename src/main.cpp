#include <iostream>
#include <string>

int main() {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    auto print_prompt = []() { std::cout << "$ "; };

    std::string input;

    print_prompt();

    while (true) {
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input.substr(0,4)=="echo"){
        std::cout << input.substr(5) << std::endl;
        }


        else if ((input == "exit")||(input=="exit 0")) {
            break;
        }

        else{
            std::cout << input << ": command not found\n";
        }

        print_prompt();
    }

    return 0;
}
