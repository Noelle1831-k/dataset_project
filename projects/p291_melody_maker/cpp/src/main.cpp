#include "app.hpp"

#include <iostream>

std::string dispatch(Store &st, History &hist, const std::vector<std::string> &tokens)
{
    std::string cmd = upper(tokens[0]);
    size_t argc = tokens.size();
    if (cmd == "LOAD") {
        if (argc != 2) {
            return "ERR SYNTAX";
        }
        return mut_load(st, hist, tokens[1]);
    }
    if (cmd == "ADD") {
        if (argc != 5) {
            return "ERR SYNTAX";
        }
        return mut_add(st, hist, tokens[1], tokens[2], tokens[3], tokens[4]);
    }
    if (cmd == "SET") {
        if (argc != 4) {
            return "ERR SYNTAX";
        }
        return mut_set(st, hist, tokens[1], tokens[2], tokens[3]);
    }
    if (cmd == "DEL") {
        if (argc != 2) {
            return "ERR SYNTAX";
        }
        return mut_del(st, hist, tokens[1]);
    }
    if (cmd == "COPY") {
        if (argc != 3) {
            return "ERR SYNTAX";
        }
        return mut_copy(st, hist, tokens[1], tokens[2]);
    }
    if (cmd == "UNDO") {
        if (argc != 1) {
            return "ERR SYNTAX";
        }
        return history_undo(st, hist);
    }
    if (cmd == "LIST") {
        if (argc != 1 && argc != 3) {
            return "ERR SYNTAX";
        }
        SelectResult picked = argc == 1 ? query_select(st, false, "", "")
                                        : query_select(st, true, tokens[1], tokens[2]);
        if (picked.code == 1) {
            return "ERR SYNTAX";
        }
        if (picked.code == 2) {
            return "ERR RANGE";
        }
        return query_render(st, picked.rows);
    }
    if (cmd == "RANK") {
        if (argc != 1 && argc != 2) {
            return "ERR SYNTAX";
        }
        int k = 3;
        if (argc == 2) {
            if (!parse_int(tokens[1], k)) {
                return "ERR SYNTAX";
            }
            if (k <= 0 || k > 1000) {
                return "ERR RANGE";
            }
        }
        std::vector<RankRow> ranked = rank_notes(st, k);
        std::string out = "TOPK " + std::to_string(ranked.size());
        for (size_t i = 0; i < ranked.size(); ++i) {
            out += "\nRK " + std::to_string(i + 1) + " " + ranked[i].id + " " +
                   std::to_string(ranked[i].score);
        }
        return out;
    }
    if (cmd == "STATS") {
        if (argc != 1) {
            return "ERR SYNTAX";
        }
        return stats_line(st);
    }
    return "ERR UNKNOWN_CMD";
}

int main(void)
{
    Store st;
    History hist;
    store_init(st);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper(tokens[0]) == "QUIT") {
            break;
        }
        std::cout << dispatch(st, hist, tokens) << "\n";
    }
    return 0;
}
