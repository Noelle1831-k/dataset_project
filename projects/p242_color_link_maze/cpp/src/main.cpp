#include "app.hpp"

#include <iostream>
#include <sstream>

static bool known_command(const std::string &cmd) {
    return cmd == "INIT" || cmd == "NODE" || cmd == "LINK" ||
           cmd == "UNDO" || cmd == "QUERY" || cmd == "SCORE" ||
           cmd == "STATS";
}

std::vector<std::string> dispatch(Store &store,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (tokens.empty()) {
        return out;
    }
    const std::string &cmd = tokens[0];
    if (cmd == "INIT") {
        std::vector<std::string> tail(tokens.begin() + 1, tokens.end());
        std::vector<long long> values;
        if (!parse_args(tail, 2, values)) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long rows = values[0];
        long long cols = values[1];
        if (!dim_ok(rows) || !dim_ok(cols)) {
            out.push_back("ERR RANGE");
            return out;
        }
        store.reset(static_cast<int>(rows), static_cast<int>(cols));
        out.push_back("OK INIT " + std::to_string(rows) + " " +
                      std::to_string(cols));
        return out;
    }
    if (!known_command(cmd)) {
        out.push_back("ERR CMD");
        return out;
    }
    if (!store.inited) {
        out.push_back("ERR NOINIT");
        return out;
    }
    if (cmd == "NODE") {
        std::vector<std::string> tail(tokens.begin() + 1, tokens.end());
        std::vector<long long> values;
        if (!parse_args(tail, 3, values)) {
            out.push_back("ERR ARGS");
            return out;
        }
        return apply_node(store, values[0], values[1], values[2]);
    }
    if (cmd == "LINK") {
        if (tokens.size() < 3) {
            out.push_back("ERR ARGS");
            return out;
        }
        long long color = 0;
        long long count = 0;
        if (!parse_int(tokens[1], color) || !parse_int(tokens[2], count)) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (count < 0 || count > 200000) {
            out.push_back("ERR ARGS");
            return out;
        }
        std::vector<std::string> tail(tokens.begin() + 3, tokens.end());
        std::vector<Coord> coords;
        int need = static_cast<int>(count * 2);
        if (!parse_path(tail, need, coords)) {
            out.push_back("ERR ARGS");
            return out;
        }
        return apply_link(store, color, coords);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return out;
        }
        std::string line;
        if (!undo(store, line)) {
            out.push_back("ERR EMPTY");
            return out;
        }
        out.push_back(line);
        return out;
    }
    if (cmd == "QUERY") {
        return handle_query(store, tokens);
    }
    if (cmd == "SCORE") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return out;
        }
        out.push_back("SCORE " + std::to_string(compute_score(store)));
        return out;
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
            return out;
        }
        out.push_back(format_stats(store));
        return out;
    }
    out.push_back("ERR CMD");
    return out;
}

std::vector<std::string> run_stream(const std::string &text) {
    Store store;
    std::vector<std::string> out;
    std::istringstream input(text);
    std::string raw;
    while (std::getline(input, raw)) {
        std::vector<std::string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, tokens);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            out.push_back(lines[i]);
        }
    }
    return out;
}

int main(void) {
    std::ostringstream buffer;
    std::string line;
    while (std::getline(std::cin, line)) {
        buffer << line << "\n";
    }
    std::vector<std::string> out = run_stream(buffer.str());
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
