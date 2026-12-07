#include "app.hpp"

#include <iostream>
#include <string>

static void print_rows(const std::vector<std::string> &rows) {
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        std::printf("%s\n", rows[i].c_str());
    }
}

static std::string dispatch(Store &state, const std::string &line, bool &active) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    const std::string word = tokens[0];
    std::vector<std::string> args;
    for (std::size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    if (word == "QUIT") {
        if (!args.empty()) {
            return "BAD_ARGS";
        }
        active = false;
        return "";
    }
    if (word == "ADD") {
        return do_add(state, args);
    }
    if (word == "UPD") {
        return do_upd(state, args);
    }
    if (word == "DEL") {
        return do_del(state, args);
    }
    if (word == "PLAN") {
        return do_plan(state, args);
    }
    if (word == "DONE") {
        return do_done(state, args);
    }
    if (word == "UNDO") {
        if (!args.empty()) {
            return "BAD_ARGS";
        }
        std::string err;
        undo(state, err);
        return err;
    }
    if (word == "LIST") {
        if (!args.empty()) {
            return "BAD_ARGS";
        }
        print_rows(list_tasks(state));
        return "";
    }
    if (word == "RANK") {
        if (args.size() != 1) {
            return "BAD_ARGS";
        }
        long long limit = 0;
        if (!parse_int(args[0], limit)) {
            return "BAD_ARGS";
        }
        if (!in_range(limit, 1, 1000)) {
            return "BAD_ARGS";
        }
        print_rows(top_k(state, limit));
        return "";
    }
    if (word == "STATS") {
        if (!args.empty()) {
            return "BAD_ARGS";
        }
        std::printf("%s\n", stats_line(state).c_str());
        return "";
    }
    return "UNKNOWN";
}

int main(void) {
    Store state = new_store();
    bool active = true;
    std::string line;
    while (active && std::getline(std::cin, line)) {
        std::string code = dispatch(state, line, active);
        if (!code.empty()) {
            std::printf("ERR %s\n", code.c_str());
        }
        if (active && history_depth(state) > MAX_HISTORY) {
            clear_history(state);
        }
    }
    return 0;
}
