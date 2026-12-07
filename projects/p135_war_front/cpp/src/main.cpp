#include "app.hpp"
#include <iostream>

std::vector<std::string> handle_init(World &world, const std::vector<std::string> &tokens) {
    std::vector<int> vals;
    if (!parse_args(tokens, 3, vals)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    bool ok = in_range(vals[0], 0, MAX_GOLD);
    ok = ok && in_range(vals[1], 0, MAX_SUPPLY);
    ok = ok && in_range(vals[2], 1, 1000);
    if (!ok) {
        return std::vector<std::string>{"ERR RANGE"};
    }
    init_store(world, vals[0], vals[1], vals[2]);
    return std::vector<std::string>{"OK INIT " + std::to_string(vals[0]) + " "
        + std::to_string(vals[1]) + " " + std::to_string(vals[2])};
}

std::vector<std::string> handle_query(World &world, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    int value = 0;
    if (!parse_int(tokens[2], value)) {
        return std::vector<std::string>{"ERR ARGS"};
    }
    if (tokens[1] != "SECTOR" && tokens[1] != "TOP") {
        return std::vector<std::string>{"ERR ARGS"};
    }
    return query_lines(world, tokens[1], value);
}

std::vector<std::string> dispatch(World &world, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "INIT") {
        return handle_init(world, tokens);
    }
    if (!world.initialized) {
        return std::vector<std::string>{"ERR STATE"};
    }
    if (cmd == "RECRUIT") {
        std::vector<int> vals;
        if (!parse_args(tokens, 1, vals)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return std::vector<std::string>{recruit(world, vals[0])};
    }
    if (cmd == "DEPLOY") {
        std::vector<int> vals;
        if (!parse_args(tokens, 2, vals)) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return std::vector<std::string>{deploy(world, vals[0], vals[1])};
    }
    if (cmd == "STEP") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return std::vector<std::string>{step(world)};
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        int depth = 0;
        int turn = 0;
        if (!undo(world, depth, turn)) {
            return std::vector<std::string>{"ERR NO_UNDO"};
        }
        return std::vector<std::string>{"OK UNDO " + std::to_string(depth) + " "
            + std::to_string(turn)};
    }
    if (cmd == "STATE") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return state_lines(world);
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return stats_lines(world);
    }
    if (cmd == "QUERY") {
        return handle_query(world, tokens);
    }
    return std::vector<std::string>{"ERR UNKNOWN"};
}

int main() {
    World world = make_world();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(world, tokens);
        for (const std::string &entry : out) {
            std::cout << entry << "\n";
        }
    }
    return 0;
}
