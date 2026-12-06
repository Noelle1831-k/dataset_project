#include <iostream>
#include <string>

#include "core.hpp"

using namespace backup;

static bool is_blank(const std::string &line) {
    for (char ch : line) {
        if (ch != ' ' && ch != '\t' && ch != '\r') {
            return false;
        }
    }
    return true;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (is_blank(line)) {
            continue;
        }
        std::vector<std::string> tokens;
        split_tokens(line, tokens);
        if (!tokens.empty() && tokens[0].size() == 4) {
            std::string up = tokens[0];
            for (size_t i = 0; i < up.size(); i++) {
                if (up[i] >= 'a' && up[i] <= 'z') {
                    up[i] = static_cast<char>(up[i] - 'a' + 'A');
                }
            }
            if (up == "QUIT") {
                break;
            }
        }
        std::string result = engine.handle(line);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
