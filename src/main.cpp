#include <iostream>
#include <string>

int main() {
    // Flush بعد كل عملية طباعة
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    auto print_prompt = []() { std::cout << "$ "; };

    std::string input;

    // اطبع الـ prompt الأول مرة واحدة
    print_prompt();

    while (true) {
        // اقرأ أمر واحد
        if (!std::getline(std::cin, input)) {
            // لا تطبع prompt عند EOF
            break;
        }

        // أمر الخروج
        if (input == "exit") {
            break;
        }

        // أي أمر غير معروف
        std::cout << input << ": command not found\n";

        // اطبع prompt فوراً بعد الرد (هذا ما يتوقعه اختبار CodeCrafters)
        print_prompt();
    }

    return 0;
}
