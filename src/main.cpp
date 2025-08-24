#include <iostream>
#include <string>

int main() {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    auto print_prompt = []() { std::cout << "$ "; };

    std::string input;
    bool iner;
    print_prompt();
    std::string built_in[]={"exit","echo","type"};
    while (true) {
        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input.substr(0,4)=="echo"){
        std::cout << input.substr(5) << std::endl;
        }

        else if (input.substr(0,4)=="type"){
            iner= false;
            for (int i =0;i<sizeof(built_in) / sizeof(built_in[0]);i++){
                   if(input.substr(5) == built_in[i]){
                       std::cout << input.substr(5) << " is a shell builtin" << std::endl;
                       iner=true;
                   }
               }
               if (!iner){std::cout << input.substr(5) <<" not found" << std::endl ;}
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
