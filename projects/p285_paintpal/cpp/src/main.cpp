#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace paintpal {

static std::vector<std::string> command_new(Store &state,
                                            const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int width = 0;
    int height = 0;
    std::string err;
    if (!parser::int_in(args[0], 1, 10000, width, err)) {
        return {err};
    }
    if (!parser::int_in(args[1], 1, 10000, height, err)) {
        return {err};
    }
    store::reset_canvas(state, width, height);
    return {"OK NEW " + std::to_string(width) + " " + std::to_string(height)};
}

static std::vector<std::string> dispatch(Store &state, const std::string &line) {
    std::vector<std::string> tokens = parser::tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "NEW") {
        return command_new(state, args);
    }
    if (!state.ready) {
        return {"ERR CANVAS"};
    }
    if (command == "STROKE") {
        return mutations::add_stroke(state, args);
    }
    if (command == "MODIFY") {
        return mutations::modify_stroke(state, args);
    }
    if (command == "DELETE") {
        return mutations::delete_stroke(state, args);
    }
    if (command == "UNDO") {
        return args.empty() ? history::undo(state) : std::vector<std::string>{"ERR SYNTAX"};
    }
    if (command == "QUERY") {
        if (!args.empty() && args[0] == "TOP") {
            std::vector<std::string> rest(args.begin() + 1, args.end());
            return ranking::handle_top(state, rest);
        }
        return query::handle_query(state, args);
    }
    if (command == "STATS") {
        return args.empty() ? analytics::compute_stats(state)
                            : std::vector<std::string>{"ERR SYNTAX"};
    }
    return {"ERR UNKNOWN"};
}

}

int main(void) {
    paintpal::Store state;
    paintpal::store::new_store(state);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = paintpal::parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> rows = paintpal::dispatch(state, line);
        for (std::size_t i = 0; i < rows.size(); i += 1) {
            std::cout << rows[i] << '\n';
        }
    }
    return 0;
}
