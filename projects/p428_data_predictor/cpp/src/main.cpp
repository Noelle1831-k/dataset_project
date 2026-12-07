#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

bool parse_values(const std::vector<std::string> &tokens,
                  int &x1, int &x2, int &y) {
    return parse_value(tokens[2], x1) && parse_value(tokens[3], x2) &&
           parse_value(tokens[4], y);
}

std::string handle(const std::vector<std::string> &tokens,
                   Store &store, History &history) {
    const std::string &command = tokens[0];
    if (command == "ADD") {
        if (tokens.size() != 5) {
            return "ERR ARGS";
        }
        int record_id = 0;
        int x1 = 0;
        int x2 = 0;
        int y = 0;
        if (!parse_id(tokens[1], record_id) ||
            !parse_values(tokens, x1, x2, y)) {
            return "ERR INT";
        }
        std::string error = mut_add(store, history, record_id, x1, x2, y);
        return error.empty() ? "OK" : error;
    }
    if (command == "UPDATE") {
        if (tokens.size() != 5) {
            return "ERR ARGS";
        }
        int record_id = 0;
        int x1 = 0;
        int x2 = 0;
        int y = 0;
        if (!parse_id(tokens[1], record_id) ||
            !parse_values(tokens, x1, x2, y)) {
            return "ERR INT";
        }
        std::string error = mut_update(store, history, record_id, x1, x2, y);
        return error.empty() ? "OK" : error;
    }
    if (command == "DEL") {
        if (tokens.size() != 2) {
            return "ERR ARGS";
        }
        int record_id = 0;
        if (!parse_id(tokens[1], record_id)) {
            return "ERR INT";
        }
        std::string error = mut_delete(store, history, record_id);
        return error.empty() ? "OK" : error;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR ARGS";
        }
        return history_undo(store, history);
    }
    if (command == "QUERY") {
        if (tokens.size() != 3) {
            return "ERR ARGS";
        }
        int low = 0;
        int high = 0;
        if (!parse_value(tokens[1], low) || !parse_value(tokens[2], high)) {
            return "ERR INT";
        }
        if (low > high) {
            return "ERR RANGE";
        }
        return query_reply(query_range(store, low, high));
    }
    if (command == "PREDICT") {
        if (tokens.size() != 4) {
            return "ERR ARGS";
        }
        int k = 0;
        int x1 = 0;
        int x2 = 0;
        if (!parse_k(tokens[1], k) || !parse_value(tokens[2], x1) ||
            !parse_value(tokens[3], x2)) {
            return "ERR INT";
        }
        return prediction_reply(store, k, x1, x2);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return "ERR ARGS";
        }
        return stats_reply(store);
    }
    return "ERR CMD";
}

int main(void) {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR ARGS\n";
            continue;
        }
        std::cout << handle(tokens, store, history) << "\n";
    }
    return 0;
}
