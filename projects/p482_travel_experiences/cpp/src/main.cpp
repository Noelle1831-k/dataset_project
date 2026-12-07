#include "app.hpp"
#include <iostream>

int main() {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string cmd = tokens[0];
        for (std::size_t i = 0; i < cmd.size(); i += 1) {
            cmd[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(cmd[i])));
        }
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> out;
        if (cmd == "ADD") {
            out = cmd_add(store, hist, tokens);
        } else if (cmd == "UPD") {
            out = cmd_update(store, hist, tokens);
        } else if (cmd == "DEL") {
            out = cmd_delete(store, hist, tokens);
        } else if (cmd == "BOOK") {
            out = cmd_book(store, hist, tokens);
        } else if (cmd == "CANCEL") {
            out = cmd_cancel(store, hist, tokens);
        } else if (cmd == "REVIEW") {
            out = cmd_review(store, hist, tokens);
        } else if (cmd == "PREF") {
            out = cmd_pref(store, hist, tokens);
        } else if (cmd == "FIND") {
            out = cmd_find(store, hist, tokens);
        } else if (cmd == "REC") {
            out = cmd_recommend(store, hist, tokens);
        } else if (cmd == "STATS") {
            out = cmd_stats(store, hist, tokens);
        } else if (cmd == "UNDO") {
            out = cmd_undo(store, hist);
        } else {
            out.push_back("ERR PARSE");
        }
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
