#include "app.hpp"

#include <iostream>

std::vector<std::string> app_dispatch(const std::vector<std::string> &tokens, Store &store, History &history) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        std::string error = mutation_add(store, history, args);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK ADD " + args[0]};
    }
    if (command == "UPDATE") {
        std::string normalized;
        std::string error = mutation_update(store, history, args, normalized);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK UPDATE " + args[0] + " " + args[1] + " " + normalized};
    }
    if (command == "REMOVE") {
        std::string error = mutation_remove(store, history, args);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK REMOVE " + args[0]};
    }
    if (command == "LIST") {
        Filters filters;
        std::string error = query_parse(args, filters);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return query_format(query_list(store, filters));
    }
    if (command == "RANK") {
        std::string form;
        int count = 0;
        std::string error = ranking_parse(args, form, count);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return ranking_format(ranking_list(store, form, count));
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        return {analytics_line(store)};
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return {"ERR SYNTAX"};
        }
        std::string op;
        std::string ident;
        if (!history_undo(history, store, op, ident)) {
            return {"ERR NO_HISTORY"};
        }
        return {"OK UNDO " + op + " " + ident};
    }
    return {"ERR CMD"};
}

int main() {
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
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        std::vector<std::string> output = app_dispatch(tokens, store, history);
        for (std::size_t pos = 0; pos < output.size(); pos += 1) {
            std::cout << output[pos] << "\n";
        }
    }
    return 0;
}
