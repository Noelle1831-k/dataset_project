#include "app.hpp"

#include <cctype>
#include <iostream>
#include <string>

bool dispatch(Store &store, History &hist, const std::vector<std::string> &tokens,
              std::vector<std::string> &out) {
    if (tokens.empty()) {
        return false;
    }
    std::string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); i += 1) {
        cmd[i] = (char)std::toupper((unsigned char)cmd[i]);
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        cmd_init(store, hist, args, out);
        return false;
    }
    if (cmd == "QUIT") {
        return true;
    }
    if (cmd == "CREATE") {
        cmd_create(store, hist, args, out);
    } else if (cmd == "SET") {
        cmd_set(store, hist, args, out);
    } else if (cmd == "EQUIP") {
        cmd_equip(store, hist, args, out);
    } else if (cmd == "LEVELUP") {
        cmd_levelup(store, hist, args, out);
    } else if (cmd == "DEL") {
        cmd_del(store, hist, args, out);
    } else if (cmd == "GET") {
        cmd_get(store, args, out);
    } else if (cmd == "LIST") {
        cmd_list(store, args, out);
    } else if (cmd == "TOP") {
        cmd_top(store, args, out);
    } else if (cmd == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
        } else {
            cmd_stats(store, out);
        }
    } else if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR ARGS");
        } else {
            std::string op;
            bool done = hist.undo(store, op);
            if (!done) {
                out.push_back("ERR EMPTY");
            } else {
                out.push_back("OK UNDO " + op);
            }
        }
    } else {
        out.push_back("ERR UNKNOWN");
    }
    return false;
}

int main(void) {
    Store store;
    History hist;
    std::string line;
    bool stopped = false;
    while (!stopped && std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> out;
        bool stop = dispatch(store, hist, tokens, out);
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
        if (stop) {
            stopped = true;
        }
    }
    return 0;
}
