#include "common.hpp"

#include <iostream>

namespace {

std::string upper_command(const std::string &raw) {
    std::string command;
    for (char ch : raw) {
        command.push_back(static_cast<char>(toupper(static_cast<unsigned char>(ch))));
    }
    return command;
}

}  // namespace

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    engine::Service service;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> tokens = engine::lex_tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> out;
        bool stop = false;
        service.handle(upper_command(tokens[0]), args, out, stop);
        for (const std::string &line : out) {
            std::cout << line << '\n';
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
