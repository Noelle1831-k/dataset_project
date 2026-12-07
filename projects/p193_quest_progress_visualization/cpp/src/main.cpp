#include "app.hpp"

#include <iostream>

struct CommandResult {
    std::vector<std::string> lines;
    bool running;
};

std::string numeric_error(const std::vector<std::string> &tokens, int count) {
    if (static_cast<int>(tokens.size()) != count + 1) {
        return "ERR ARGS";
    }
    for (int i = 1; i <= count; i += 1) {
        ll value = 0;
        if (!parse_int(tokens[static_cast<std::size_t>(i)], value)) {
            return "ERR NUM";
        }
    }
    return "";
}

CommandResult dispatch(State &state, const std::vector<std::string> &tokens) {
    CommandResult result;
    result.running = true;
    std::string command = tokens[0];
    for (std::size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[i])));
    }
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            result.lines.push_back("ERR ARGS");
            return result;
        }
        result.lines.push_back("OK QUIT");
        result.running = false;
        return result;
    }
    if (command == "INIT") {
        if (tokens.size() != 1) {
            result.lines.push_back("ERR ARGS");
            return result;
        }
        state.quests.clear();
        history_clear(state);
        result.lines.push_back("OK INIT");
        return result;
    }
    if (command == "ADD" || command == "UPDATE") {
        std::string error = numeric_error(tokens, 4);
        if (!error.empty()) {
            result.lines.push_back(error);
            return result;
        }
        std::vector<ll> values;
        numeric_args(tokens, 4, values);
        if (command == "ADD") {
            result.lines.push_back(add_quest(state, static_cast<int>(values[0]),
                static_cast<int>(values[1]), static_cast<int>(values[2]),
                static_cast<int>(values[3])));
        } else {
            result.lines.push_back(update_quest(state, static_cast<int>(values[0]),
                static_cast<int>(values[1]), static_cast<int>(values[2]),
                static_cast<int>(values[3])));
        }
        return result;
    }
    if (command == "ACT") {
        std::string error = numeric_error(tokens, 2);
        if (!error.empty()) {
            result.lines.push_back(error);
            return result;
        }
        std::vector<ll> values;
        numeric_args(tokens, 2, values);
        result.lines.push_back(apply_act(state, static_cast<int>(values[0]),
            static_cast<int>(values[1])));
        return result;
    }
    if (command == "REMOVE") {
        std::string error = numeric_error(tokens, 1);
        if (!error.empty()) {
            result.lines.push_back(error);
            return result;
        }
        std::vector<ll> values;
        numeric_args(tokens, 1, values);
        result.lines.push_back(remove_quest(state, static_cast<int>(values[0])));
        return result;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            result.lines.push_back("ERR ARGS");
            return result;
        }
        if (!history_available(state)) {
            result.lines.push_back("ERR NO_HISTORY");
            return result;
        }
        history_undo(state);
        result.lines.push_back("OK UNDO");
        return result;
    }
    if (command == "VIEW") {
        ViewRequest request;
        if (!parse_view(tokens, request)) {
            result.lines.push_back("ERR ARGS");
            return result;
        }
        if (request.mode == "id") {
            result.lines.push_back(render_one(state, static_cast<int>(request.value)));
        } else if (request.mode == "rank") {
            result.lines = render_rank(state, static_cast<int>(request.value));
        } else if (request.mode == "stats") {
            result.lines.push_back(format_stats(state));
        } else {
            result.lines = render_list(state, request.mode);
        }
        return result;
    }
    result.lines.push_back("ERR UNKNOWN_CMD");
    return result;
}

int main(void) {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        CommandResult result = dispatch(state, tokens);
        for (const std::string &output : result.lines) {
            std::cout << output << "\n";
        }
        if (!result.running) {
            break;
        }
    }
    return 0;
}
