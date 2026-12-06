#include "app.hpp"

static bool numeric_command(Store &store, const std::vector<std::string> &tokens,
                            std::string &output) {
    const std::string &command = tokens[0];
    if (command == "ADD") {
        expect_argc(tokens, 5);
        std::string pid = expect_id(tokens[1]);
        std::string cid = expect_id(tokens[2]);
        int cell = parse_integer(tokens[3], 0, 63);
        int duration = parse_integer(tokens[4], 100, 600000);
        int speed = parse_integer(tokens[5], 250, 40000);
        output = add_clip(store, pid, cid, cell, duration, speed);
        return true;
    }
    if (command == "MOVE") {
        expect_argc(tokens, 2);
        std::string cid = expect_id(tokens[1]);
        int cell = parse_integer(tokens[2], 0, 63);
        output = move_clip(store, cid, cell);
        return true;
    }
    if (command == "UPDATE") {
        expect_argc(tokens, 3);
        std::string cid = expect_id(tokens[1]);
        int duration = parse_integer(tokens[2], 100, 600000);
        int speed = parse_integer(tokens[3], 250, 40000);
        output = update_clip(store, cid, duration, speed);
        return true;
    }
    return false;
}

static std::string query_command(const Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() == 2) {
        return query_report(store, expect_id(tokens[1]), "", 0, 0);
    }
    if (tokens.size() != 5) {
        throw CommandError("SYNTAX");
    }
    std::string pid = expect_id(tokens[1]);
    std::string field = tokens[2];
    if (field != "cell" && field != "duration" && field != "speed") {
        throw CommandError("ARGS");
    }
    int low = parse_integer(tokens[3], 0, 1000000000);
    int high = parse_integer(tokens[4], 0, 1000000000);
    if (low > high) {
        throw CommandError("ARGS");
    }
    return query_report(store, pid, field, low, high);
}

std::string dispatch(Store &store, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return "";
    }
    const std::string &command = tokens[0];
    if (command == "CREATE") {
        expect_argc(tokens, 3);
        std::string pid = expect_id(tokens[1]);
        int rows = parse_integer(tokens[2], 1, 8);
        int cols = parse_integer(tokens[3], 1, 8);
        return create_project(store, pid, rows, cols);
    }
    if (command == "REMOVE") {
        expect_argc(tokens, 1);
        return remove_clip(store, expect_id(tokens[1]));
    }
    if (command == "UNDO") {
        expect_argc(tokens, 0);
        return "OK UNDO " + history_undo(store);
    }
    if (command == "QUERY") {
        return query_command(store, tokens);
    }
    if (command == "RANK") {
        expect_argc(tokens, 2);
        std::string pid = expect_id(tokens[1]);
        int limit = parse_integer(tokens[2], 1, 1024);
        return rank_report(store, pid, limit);
    }
    if (command == "STATS") {
        expect_argc(tokens, 1);
        return stats_report(store, expect_id(tokens[1]));
    }
    std::string output;
    if (numeric_command(store, tokens, output)) {
        return output;
    }
    throw CommandError("SYNTAX");
}

int run_cli() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.size() == 1 && tokens[0] == "QUIT") {
            break;
        }
        if (tokens.empty()) {
            continue;
        }
        try {
            std::string output = dispatch(store, line);
            if (!output.empty()) {
                std::cout << output << "\n";
            }
        } catch (const CommandError &error) {
            std::cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}

int main() {
    return run_cli();
}
