#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &fields) {
    Command command;
    std::string error;
    if (!parse_mutation(fields, command, error)) {
        return {"ERR " + error};
    }
    if (command.name != "QUERY") {
        return {apply_command(store, history, command)};
    }
    const std::string &sub = command.words[0];
    if (sub == "list" || sub == "filter" || sub == "box" || sub == "find") {
        return run_query(store, command);
    }
    if (sub == "top") {
        return run_top(store, command.nums[0], command.words[1]);
    }
    if (sub == "hist") {
        return run_hist(store, command.words[1]);
    }
    if (sub == "stats") {
        return run_stats(store);
    }
    return {"ERR CMD"};
}

int run_stream() {
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> fields = tokenize(raw);
        if (fields.empty()) {
            continue;
        }
        if (fields[0] == "QUIT") {
            if (fields.size() == 1) {
                break;
            }
            std::cout << "ERR ARGS\n";
            continue;
        }
        std::vector<std::string> lines;
        try {
            lines = dispatch(store, history, fields);
        } catch (...) {
            lines = {"ERR STATE"};
        }
        for (const auto &line : lines) {
            std::cout << line << "\n";
        }
    }
    return 0;
}

int main() {
    return run_stream();
}
