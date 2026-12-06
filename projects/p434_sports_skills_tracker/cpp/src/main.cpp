#include "app.hpp"

#include <iostream>

static void append_rows(std::vector<std::string> &out, const std::vector<std::string> &rows) {
    for (std::size_t i = 0; i < rows.size(); ++i) {
        out.push_back(rows[i]);
    }
}

int dispatch(Store &store, const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    const std::string &verb = tokens[0];
    if (verb == "ADD") {
        out.push_back(do_add(store, tokens));
        return 1;
    }
    if (verb == "LOG") {
        out.push_back(do_log(store, tokens));
        return 1;
    }
    if (verb == "SET") {
        out.push_back(do_set(store, tokens));
        return 1;
    }
    if (verb == "DEL") {
        out.push_back(do_del(store, tokens));
        return 1;
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return 1;
        }
        out.push_back(history_undo(store));
        return 1;
    }
    if (verb == "TOP") {
        if (tokens.size() < 2 || tokens.size() > 3) {
            out.push_back("ERR ARGS");
            return 1;
        }
        long long k = 0;
        if (!parse_int(tokens[1], k)) {
            out.push_back("ERR ARGS");
            return 1;
        }
        if (k < 1 || k > TOP_LIMIT) {
            out.push_back("ERR RANGE");
            return 1;
        }
        const std::string *category = NULL;
        if (tokens.size() == 3) {
            if (!is_ident(tokens[2], MAX_CATEGORY_LEN)) {
                out.push_back("ERR ARGS");
                return 1;
            }
            category = &tokens[2];
        }
        append_rows(out, top_lines(store, (int)k, category));
        return 1;
    }
    if (verb == "LIST") {
        const std::string *category = NULL;
        if (tokens.size() > 2) {
            out.push_back("ERR ARGS");
            return 1;
        }
        if (tokens.size() == 2) {
            if (!is_ident(tokens[1], MAX_CATEGORY_LEN)) {
                out.push_back("ERR ARGS");
                return 1;
            }
            category = &tokens[1];
        }
        append_rows(out, list_lines(store, category));
        return 1;
    }
    if (verb == "SEARCH") {
        if (tokens.size() != 2) {
            out.push_back("ERR ARGS");
            return 1;
        }
        if (!is_ident(tokens[1], MAX_NAME_LEN)) {
            out.push_back("ERR ARGS");
            return 1;
        }
        append_rows(out, search_lines(store, tokens[1]));
        return 1;
    }
    if (verb == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return 1;
        }
        out.push_back(stats_line(store));
        return 1;
    }
    if (verb == "QUIT") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return 1;
        }
        return 0;
    }
    out.push_back("ERR CMD");
    return 1;
}

int main() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> rows;
        int rc = dispatch(store, tokens, rows);
        if (rc == 0) {
            break;
        }
        for (std::size_t i = 0; i < rows.size(); ++i) {
            std::cout << rows[i] << "\n";
        }
    }
    return 0;
}
