#include "app.hpp"

#include <iostream>

int run_cli() {
    Store st;
    History h;
    store_init(st);
    std::vector<std::string> out;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = split_ws(line);
        if (parts.empty()) {
            continue;
        }
        std::string cmd = parts[0];
        if (cmd == "QUIT" || cmd == "EOF") {
            break;
        }
        if (cmd == "ADD_EXP") {
            cmd_add_exp(st, h, parts, out);
        } else if (cmd == "ADD_TRIAL") {
            cmd_add_trial(st, h, parts, out);
        } else if (cmd == "SET_STATE") {
            cmd_set_state(st, h, parts, out);
        } else if (cmd == "UNDO") {
            cmd_undo(st, h, parts, out);
        } else if (cmd == "LIST_EXP") {
            cmd_list_exp(st, parts, out);
        } else if (cmd == "TOP_EXP") {
            cmd_top_exp(st, parts, out);
        } else if (cmd == "STATS") {
            cmd_stats(st, parts, out);
        } else if (cmd == "RESET") {
            cmd_reset(st, h, out);
        } else {
            out.push_back("ERR UNKNOWN");
        }
    }
    for (size_t i = 0; i < out.size(); i++) {
        std::cout << out[i] << "\n";
    }
    return 0;
}

int main() {
    return run_cli();
}
