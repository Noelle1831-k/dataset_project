#include <iostream>

#include "app.hpp"

namespace th {

std::vector<std::string> cmd_undo(Store &store, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!args.empty()) {
        lines.push_back("ERR E_CMD");
        return lines;
    }
    Event reverted;
    if (!undo(store, reverted)) {
        lines.push_back("ERR E_EMPTY");
        return lines;
    }
    lines.push_back("OK UNDO " + std::to_string(reverted.eid));
    return lines;
}

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    std::vector<std::string> rest(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        return cmd_add(store, rest);
    }
    if (cmd == "UPDATE") {
        return cmd_update(store, rest);
    }
    if (cmd == "DEL") {
        return cmd_del(store, rest);
    }
    if (cmd == "UNDO") {
        return cmd_undo(store, rest);
    }
    if (cmd == "FIND") {
        return cmd_find(store, rest);
    }
    if (cmd == "RANK") {
        return cmd_rank(store, rest);
    }
    if (cmd == "HUNT") {
        return cmd_hunt(store, rest);
    }
    if (cmd == "STATS") {
        return cmd_stats(store, rest);
    }
    std::vector<std::string> lines;
    lines.push_back("ERR E_CMD");
    return lines;
}

void run(const std::string &text) {
    Store store = new_store();
    std::size_t pos = 0;
    while (pos <= text.size()) {
        std::size_t end = text.find('\n', pos);
        if (end == std::string::npos) {
            end = text.size();
        }
        std::string line = text.substr(pos, end - pos);
        std::vector<std::string> tokens = tokenize(line);
        if (!tokens.empty()) {
            if (tokens[0] == "QUIT") {
                break;
            }
            std::vector<std::string> lines = dispatch(store, tokens);
            for (std::size_t i = 0; i < lines.size(); i += 1) {
                std::cout << lines[i] << '\n';
            }
        }
        pos = end + 1;
    }
}

}  // namespace th

int main() {
    std::ios::sync_with_stdio(false);
    std::string all;
    std::string line;
    while (std::getline(std::cin, line)) {
        all += line;
        all += '\n';
    }
    th::run(all);
    return 0;
}
