#include "app.hpp"

#include <iostream>

namespace vst {
namespace {

std::string upper_ascii(const std::string& value) {
    std::string out = value;
    for (char& ch : out) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

}  // namespace

Lines dispatch(Store& store, const std::vector<std::string>& tokens) {
    const std::string command = upper_ascii(tokens[0]);
    if (command == "NEW") {
        return new_project(store, tokens);
    }
    if (command == "CUE") {
        return add_cue(store, tokens);
    }
    if (command == "TR") {
        return set_translation(store, tokens);
    }
    if (command == "DEL") {
        return delete_cue(store, tokens);
    }
    if (command == "VIEW") {
        return view(store, tokens);
    }
    if (command == "STATS") {
        return stats(store, tokens);
    }
    if (command == "UNDO") {
        return undo_command(store, tokens);
    }
    return {fail("SYNTAX")};
}

int run() {
    std::ios::sync_with_stdio(false);
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_ascii(tokens[0]) == "QUIT") {
            break;
        }
        Lines output = dispatch(store, tokens);
        for (const std::string& out : output) {
            std::cout << out << '\n';
        }
    }
    return 0;
}

}  // namespace vst

int main() {
    return vst::run();
}
