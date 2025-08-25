#include <iostream>
#include <string>
#include <cstdlib>
#include <vector>
#include <sstream>
#include <filesystem>
#include <unistd.h>
#include <random>
#include <cstdlib>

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
    std::vector<std::string> args;
    auto print_prompt = []() { std::cout << "$ "; };
    std::string input;
    bool iner;
    std::string argy;
    print_prompt();
    int index;
    std::string ex_dir;
    while (true) {
        if (!std::getline(std::cin, input)) {
            break;
        }
        if(input.length()<1){continue;}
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
                        std::cout << input.substr(5) << " is " << ex_dir << std::endl;
                        iner=true;
                   }
               }
               if (!iner){std::cout << input.substr(5) <<" not found" << std::endl ;}
        }

        else if ((input == "exit")||(input=="exit 0")) {
            break;
        }
        else{
            args.clear();
            if (input.find(" ")!=std::string::npos){
                ex_dir=search(input.substr(0,input.find(" ")));
            }
            else{
                ex_dir=search(input);
            }
            if (ex_dir.size()>0){
                argy=input;
                while (argy.find(" ")!=std::string::npos){
                    args.push_back(argy.substr(0,argy.find(" ")));
                    argy=argy.substr(argy.find(" ")+1);
                }
                args.push_back(argy.substr(0,argy.find(" ")));
                std::cout << "Program was passed " << args.size() << " args (including program name)." << std::endl;
                index=0;
                for (auto &b:args){
                    std::cout << "Arg #" << index ;
                    index++;
                    if (index==1){std::cout<<  " (program name)";}
                    std::cout << ": " << b <<  std::endl;
                }
                system(("./"+ex_dir+"/"+input).c_str());
            }
            else{std::cout << input << ": command not found\n";}
        }

        print_prompt();
    }

    return 0;
}
