#include "app.hpp"

#include <iostream>

static std::vector<std::string> dispatch(const std::string &verb, const std::vector<std::string> &args, Store &st, History &hist) {
    std::vector<std::string> lines;
    if (verb == "TEAM") {
        lines.push_back(apply_team(st, hist, args));
    } else if (verb == "GAME") {
        lines.push_back(apply_game(st, hist, args));
    } else if (verb == "UPDATE") {
        lines.push_back(apply_update(st, hist, args));
    } else if (verb == "DEL") {
        lines.push_back(apply_del(st, hist, args));
    } else if (verb == "UNDO") {
        if (args.size() != 0) {
            lines.push_back("ERR USAGE");
        } else {
            lines.push_back(hist.undo(st));
        }
    } else if (verb == "LIST") {
        lines = list_games(st, args);
    } else if (verb == "STATS") {
        lines = cmd_stats(st, args);
    } else if (verb == "RANK") {
        lines = cmd_rank(st, args);
    } else {
        lines.push_back("ERR SYNTAX");
    }
    return lines;
}

int main() {
    std::ios::sync_with_stdio(false);
    Store st;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string verb;
        std::vector<std::string> args;
        if (!parse_command(line, verb, args)) {
            continue;
        }
        if (verb == "QUIT") {
            break;
        }
        std::vector<std::string> produced = dispatch(verb, args, st, hist);
        for (std::size_t i = 0; i < produced.size(); i += 1) {
            if (!produced[i].empty()) {
                std::cout << produced[i] << "\n";
            }
        }
    }
    return 0;
}
