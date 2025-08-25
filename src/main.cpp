#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include <sstream>
#include <filesystem>
#include <unistd.h>

namespace fs = std::filesystem;

std::string built_in[]={"exit","echo","type"};
std::vector<std::string> on_path;

std::string search(std::string ex_file){
    std::string path = getenv("PATH");
    std::string ex_path;
    std::stringstream ss(path);
    std::string handel;
    while(std::getline(ss,handel,':')){
        on_path.push_back(handel);
        ex_path=handel+"/"+ex_file;
        if (access(ex_path.c_str(),X_OK)==0){
            return ex_path;
        }
    }
    return "";//not found
}

int main() {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    auto print_prompt = []() { std::cout << "$ "; };
    std::string input;
    bool iner;
    print_prompt();
    std::string ex_dir;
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
               if (!iner){
                   ex_dir=search(input.substr(5));
                   if (ex_dir.size()>0){
                        std::cout << input.substr(5) << " : is " << ex_dir << std::endl;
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
