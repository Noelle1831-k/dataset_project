#include "app.hpp"

#include <iostream>

static bool execute(Store &store, History &history, const std::string &line,
                    std::string &output, bool &should_stop) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        output.clear();
        should_stop = false;
        return true;
    }
    std::string command;
    if (!parse_command(tokens, command)) {
        output = "ERR SYNTAX";
        should_stop = false;
        return true;
    }
    std::vector<std::string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (command == "INIT") {
        int capacity = 100;
        if (!args.empty()) {
            std::string error;
            if (!parse_range(args[0], 1, 200, capacity, error)) {
                output = "ERR " + error;
                should_stop = false;
                return true;
            }
        }
        store.reset(capacity);
        history.clear();
        output = "OK INIT " + std::to_string(capacity);
        should_stop = false;
        return true;
    }
    std::string message;
    std::string error;
    bool success = true;
    if (command == "ADD") {
        success = add_quest(store, history, args, message, error);
    } else if (command == "UPDATE") {
        success = update_quest(store, history, args, message, error);
    } else if (command == "DELETE") {
        success = delete_quest(store, history, args, message, error);
    } else if (command == "UNDO") {
        std::string action;
        std::string qid;
        if (!history.undo(store, action, qid)) {
            output = "ERR NO_UNDO";
        } else {
            output = "OK UNDO " + action + " " + qid;
        }
        should_stop = false;
        return true;
    } else if (command == "QUERY") {
        success = query_one(store, args, message, error);
    } else if (command == "LIST") {
        success = list_quests(store, args, message, error);
    } else if (command == "TOP") {
        int limit = 0;
        if (!parse_range(args[0], 1, 200, limit, error)) {
            success = false;
        } else {
            message = rank_lines(store.values(), limit);
            success = true;
        }
    } else if (command == "STATS") {
        message = stats_report(store);
        success = true;
    } else {
        output = "OK BYE";
        should_stop = true;
        return true;
    }
    if (!success) {
        output = "ERR " + error;
    } else {
        output = message;
    }
    should_stop = false;
    return true;
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string output;
        bool should_stop = false;
        execute(store, history, line, output, should_stop);
        if (!output.empty()) {
            std::cout << output << "\n";
        }
        if (should_stop) {
            break;
        }
    }
    return 0;
}
