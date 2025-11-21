#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;

int main() {
    std::string dir = "input";

    // Garante que o diretório existe
    fs::create_directories(dir);

    // Percorre todos os arquivos do diretório
    for (const auto& entry : fs::directory_iterator(dir)) {

        // Verifica se é arquivo e termina com ".out"
        if (entry.is_regular_file() && entry.path().extension() == ".out") {
            
            std::cout << "Lendo arquivo: " << entry.path().string() << "\n";

            std::ifstream file(entry.path());
            if (!file.is_open()) {
                std::cerr << "Erro ao abrir " << entry.path() << "\n";
                continue;
            }

            std::string line;
            while (std::getline(file, line)) {
                std::cout << line << "\n";
            }

            std::cout << "-------------------------------\n";
        }
    }

    return 0;
}
