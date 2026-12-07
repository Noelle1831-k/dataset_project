#include "app.hpp"

#include <iostream>

std::vector<std::string> Engine::dispatch(const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    if (command == "ADD") {
        return do_add(tokens);
    }
    if (command == "UPDATE") {
        return do_update(tokens);
    }
    if (command == "DEL") {
        return do_delete(tokens);
    }
    if (command == "PURGE") {
        return do_purge(tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return { "ERR ARGS" };
        }
        return { history_replay(store, journal) };
    }
    if (command == "QUERY") {
        return do_query(tokens);
    }
    if (command == "TOP") {
        return do_top(tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return { "ERR ARGS" };
        }
        return { format_stats(compute_stats(store)) };
    }
    return { "ERR UNKNOWN_CMD" };
}

std::vector<std::string> Engine::do_add(const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return { "ERR ARGS" };
    }
    long long id = 0;
    if (!parse_id(tokens[1], id)) {
        return { "ERR BAD_ID" };
    }
    if (!valid_word(tokens[2], MAX_NAME)) {
        return { "ERR BAD_NAME" };
    }
    long long size = 0;
    if (!parse_unsigned(tokens[3], MAX_BYTES, size)) {
        return { "ERR BAD_SIZE" };
    }
    if (!parse_owner(tokens[4])) {
        return { "ERR BAD_OWNER" };
    }
    long long depth = 0;
    if (!parse_unsigned(tokens[5], MAX_DEPTH, depth)) {
        return { "ERR BAD_DEPTH" };
    }
    return { apply_add(store, journal, id, tokens[2], size, tokens[4], static_cast<int>(depth)) };
}

std::vector<std::string> Engine::do_update(const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return { "ERR ARGS" };
    }
    long long id = 0;
    if (!parse_id(tokens[1], id)) {
        return { "ERR BAD_ID" };
    }
    long long size = 0;
    if (!parse_unsigned(tokens[2], MAX_BYTES, size)) {
        return { "ERR BAD_SIZE" };
    }
    return { apply_update(store, journal, id, size) };
}

std::vector<std::string> Engine::do_delete(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return { "ERR ARGS" };
    }
    long long id = 0;
    if (!parse_id(tokens[1], id)) {
        return { "ERR BAD_ID" };
    }
    return { apply_delete(store, journal, id) };
}

std::vector<std::string> Engine::do_purge(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return { "ERR ARGS" };
    }
    if (!parse_owner(tokens[1])) {
        return { "ERR BAD_OWNER" };
    }
    return { apply_purge(store, journal, tokens[1]) };
}

std::vector<std::string> Engine::do_query(const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return { "ERR ARGS" };
    }
    long long low = 0;
    long long high = 0;
    if (!parse_bounds(tokens[1], tokens[2], low, high)) {
        return { "ERR BAD_RANGE" };
    }
    std::string owner = tokens[3];
    if (owner != "*" && !parse_owner(owner)) {
        return { "ERR BAD_OWNER" };
    }
    std::vector<Dir> rows = query_range(store, low, high, owner);
    std::vector<std::string> lines;
    lines.push_back("OK QUERY " + std::to_string(rows.size()));
    std::vector<std::string> rendered = render_rows(rows);
    for (size_t index = 0; index < rendered.size(); index += 1) {
        lines.push_back(rendered[index]);
    }
    return lines;
}

std::vector<std::string> Engine::do_top(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return { "ERR ARGS" };
    }
    long long k = 0;
    if (!parse_unsigned(tokens[1], MAX_ID, k) || k < 1) {
        return { "ERR BAD_K" };
    }
    std::vector<Dir> rows = top_k(store, k);
    std::vector<std::string> lines;
    lines.push_back("OK TOP " + std::to_string(rows.size()));
    std::vector<std::string> rendered = render_ranked(rows);
    for (size_t index = 0; index < rendered.size(); index += 1) {
        lines.push_back(rendered[index]);
    }
    return lines;
}

int main() {
    std::ios::sync_with_stdio(false);
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> produced = engine.dispatch(tokens);
        for (size_t index = 0; index < produced.size(); index += 1) {
            std::cout << produced[index] << "\n";
        }
    }
    std::cout.flush();
    return 0;
}
