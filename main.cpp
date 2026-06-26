#include "json.hpp"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <string>

int usage(void) {
    printf("Usage: json <file>\n");
    return 1;
}

std::string read_input(std::optional<const std::string> filename) {
    if (filename.has_value()) {
        std::ifstream file(*filename);
        if (!file.is_open()) {
            throw std::runtime_error("Failed to open a file: " + *filename);
        }

        std::string contents((std::istreambuf_iterator<char>(file)),
                             std::istreambuf_iterator<char>());
        return contents;

    } else {
        std::string contents((std::istreambuf_iterator<char>(std::cin)),
                             std::istreambuf_iterator<char>());
        return contents;
    }
}

int main(int argc, char **argv) {
    try {
        std::string contents{};
        if (argc == 1) {
            contents = read_input(std::nullopt);
        } else if (argc == 2) {
            contents = read_input(argv[1]);
        } else {
            return usage();
        }
        Parser json(contents);
    } catch (const std::exception &e) {
        std::cout << e.what() << std::endl;
        std::exit(-1);
    }

    return 0;
}
