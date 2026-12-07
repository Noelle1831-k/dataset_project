#include "app.hpp"

struct Outcome {
    bool stop;
    std::string error;
};

static std::string add_command(Store &state,
                               const std::vector<std::string> &tokens) {
    if (tokens.size() != 7) {
        return "ARGS";
    }
    int node_id = parser::parse_range(tokens[2], 1, 1000000000);
    std::string name = tokens[3];
    int cost = parser::parse_range(tokens[4], 0, 1000000);
    int power = parser::parse_range(tokens[5], 0, 1000000);
    int prereq = parser::parse_range(tokens[6], 0, 1000000000);
    if (node_id == -1 || cost == -1 || power == -1 || prereq == -1) {
        return "ARGS";
    }
    if (!parser::valid_name(name)) {
        return "ARGS";
    }
    std::string error =
        mutations::add_node(state, node_id, name, cost, power, prereq);
    if (!error.empty()) {
        return error;
    }
    std::cout << "OK ADD " << node_id << "\n";
    return "";
}

static std::string node_command(Store &state,
                                const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ARGS";
    }
    std::string operation = tokens[1];
    if (operation == "ADD") {
        return add_command(state, tokens);
    }
    if (operation == "UPDATE") {
        if (tokens.size() != 5) {
            return "ARGS";
        }
        int node_id = parser::parse_range(tokens[2], 1, 1000000000);
        int cost = parser::parse_range(tokens[3], 0, 1000000);
        int power = parser::parse_range(tokens[4], 0, 1000000);
        if (node_id == -1 || cost == -1 || power == -1) {
            return "ARGS";
        }
        std::string error = mutations::update_node(state, node_id, cost, power);
        if (!error.empty()) {
            return error;
        }
        std::cout << "OK UPDATE " << node_id << "\n";
        return "";
    }
    if (operation == "REMOVE") {
        if (tokens.size() != 3) {
            return "ARGS";
        }
        int node_id = parser::parse_range(tokens[2], 1, 1000000000);
        if (node_id == -1) {
            return "ARGS";
        }
        std::string error = mutations::remove_node(state, node_id);
        if (!error.empty()) {
            return error;
        }
        std::cout << "OK REMOVE " << node_id << "\n";
        return "";
    }
    return "CMD";
}

static Outcome process(Store &state,
                       const std::vector<std::string> &tokens) {
    Outcome outcome{false, ""};
    if (tokens.empty()) {
        return outcome;
    }
    std::string command = tokens[0];
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            outcome.error = "ARGS";
        } else {
            outcome.stop = true;
        }
        return outcome;
    }
    if (command == "INIT") {
        if (state.initialized) {
            outcome.error = "STATE";
            return outcome;
        }
        if (tokens.size() != 3) {
            outcome.error = "ARGS";
            return outcome;
        }
        int points = parser::parse_range(tokens[2], 0, 1000000000);
        if (points == -1 || !parser::valid_name(tokens[1])) {
            outcome.error = "ARGS";
            return outcome;
        }
        store::reset_store(state, tokens[1], points);
        std::cout << "OK INIT " << tokens[1] << " " << points << "\n";
        return outcome;
    }
    if (!state.initialized) {
        outcome.error = "NO_INIT";
        return outcome;
    }
    if (command == "NODE") {
        outcome.error = node_command(state, tokens);
        return outcome;
    }
    if (command == "LEARN") {
        if (tokens.size() != 2) {
            outcome.error = "ARGS";
            return outcome;
        }
        int node_id = parser::parse_range(tokens[1], 1, 1000000000);
        if (node_id == -1) {
            outcome.error = "ARGS";
            return outcome;
        }
        std::string error = mutations::learn_node(state, node_id);
        if (!error.empty()) {
            outcome.error = error;
            return outcome;
        }
        std::cout << "OK LEARN " << node_id << " "
                  << store::remaining_points(state) << "\n";
        return outcome;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            outcome.error = "ARGS";
            return outcome;
        }
        std::string kind;
        int node_id = 0;
        if (!history::undo(state, kind, node_id)) {
            outcome.error = "HISTORY";
            return outcome;
        }
        std::cout << "OK UNDO " << kind << " " << node_id << "\n";
        return outcome;
    }
    if (command == "QUERY") {
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> lines;
        std::string error = query::execute(state, args, lines);
        if (!error.empty()) {
            outcome.error = error;
            return outcome;
        }
        for (const auto &line : lines) {
            std::cout << line << "\n";
        }
        return outcome;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            outcome.error = "ARGS";
            return outcome;
        }
        std::cout << analytics::report(state) << "\n";
        return outcome;
    }
    outcome.error = "CMD";
    return outcome;
}

int main(void) {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::split_line(line);
        Outcome outcome = process(g_store, tokens);
        if (!outcome.error.empty()) {
            std::cout << "ERR " << outcome.error << "\n";
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
