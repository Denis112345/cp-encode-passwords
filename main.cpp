#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <thread>
#include <chrono>


const std::string PASS = "1234";
const std::string PASSWORDS_PATH = "/home/testuser/Desktop/Work/ObsidianMaster/Работа/Пароли.md";
const int SHIFR_STEP = 3;


std::string encode_string(std::string decode_pass) {
    for(char &c : decode_pass  ) {
        c += SHIFR_STEP;
    }

    return decode_pass;
}

std::string decode_string(std::string encode_pass) {
    for(char &c : encode_pass) {
        c -= SHIFR_STEP;
    }

    return encode_pass;
}


void copy_to_clipboard(std::string text) {
    FILE* pipe1 = popen("wl-copy", "w");
    if (pipe1) {
        fputs(text.c_str(), pipe1);
        pclose(pipe1);
    }

    FILE* pipe2 = popen("wl-copy --primary", "w");
    if (pipe2) {
        fputs(text.c_str(), pipe2);
        pclose(pipe2);
    }

    std::cout << "[Скопировано в оба буфера!]\n";
}

void get_passwords() {
    std::ifstream file(PASSWORDS_PATH);

    if (file.is_open()) {
        std::cout << "Passwords: \n";
        std::string line;
        
        int i = 1;

        std::vector<std::string> decode_passwrods;

        while (std::getline(file, line)) {
            size_t pos = line.find(" - ");

            if (pos == std::string::npos) {
                break;
            }

            std::string name = line.substr(0, pos);

            std::string encode_pass = line.substr(pos + 3);
            std::string decode_pass = decode_string(encode_pass);
            
            std::cout << i << ". " << name << "\n";
            decode_passwrods.push_back(decode_pass);
            i++;
        }

        std::string choice;

        std::cout << "\nChoice: ";
        std::cin >> choice;

        int number_choice = std::stoi(choice);

        copy_to_clipboard(decode_passwrods[number_choice - 1]);

        file.close();
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void encode_passwords() {
    std::cout << "Enter your password and enter 'end' for get encoded passwords\n\n";
    std::vector<std::string> passwords;

    while (true) {
        std::string pass;
        std::cout << "pass: ";
        
        std::getline(std::cin, pass);

        if (pass == "end") {

            for(int i = 0; i < passwords.size(); i++) {
                std::cout << i + 1 << ". " << encode_string(passwords[i]) << "\n";
            }
            break;
        }
        passwords.push_back(pass);
    }
}


int main(int argc, char* argv[]) {
    if (argc > 1) {
        std::string arg = argv[1]; 
        
        if (arg == "--list") {
            get_passwords();
            return 0;
        }
    }

    std::cout << "Choice option: \n 0: Exit \n 1: Get passwords;\n 2: Shifr passwords;\n\n";
    std::cout << "Your choice: ";

    char choice;

    std::cin >> choice;
    std::cin.ignore();

    switch (choice)
    {
        case '1': {
            get_passwords();
            break;
        }

        case '2': {
            encode_passwords();
            break;
        }

        case '0':
            std::cout << "Exit\n";
        default:
            std::cout << "Error: Choice one number in this list - 0,1,2";
            break;
    }

    return 0;
}

