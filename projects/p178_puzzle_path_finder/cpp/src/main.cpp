#include "app.hpp"

std::string undo_line(State &state) {
    char kind = history_undo(state);
    if (kind == '\0') {
        return "ERR NO_HISTORY";
    }
    state.undos += 1;
    std::string label = "STEP";
    if (kind == 'P') {
        label = "PLACE";
    } else if (kind == 'R') {
        label = "ROTATE";
    }
    return "OK UNDO " + label +
        " moves=" + std::to_string(state.moves) +
        " arrows=" + std::to_string(state.arrow_count) +
        " pos=" + std::to_string(state.pos_x + 1) + "," +
        std::to_string(state.pos_y + 1);
}

std::string dispatch(State &state, const std::string &command,
                     const std::vector<std::string> &args, bool &stop) {
    stop = false;
    if (command == "QUIT") {
        if (!args.empty()) {
            return "ERR BAD_ARGS";
        }
        stop = true;
        return "";
    }
    state.commands += 1;
    if (command == "INIT") {
        return do_init(state, args);
    }
    if (!state.active) {
        return "ERR NO_INIT";
    }
    if (command == "PLACE") {
        return do_place(state, args);
    }
    if (command == "ROTATE") {
        return do_rotate(state, args);
    }
    if (command == "STEP") {
        return do_step(state, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR BAD_ARGS";
        }
        return undo_line(state);
    }
    if (command == "EVAL") {
        if (!args.empty()) {
            return "ERR BAD_ARGS";
        }
        return eval_line(state);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR BAD_ARGS";
        }
        return stats_line(state);
    }
    return "ERR UNKNOWN";
}

int main() {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        bool stop = false;
        std::string output = dispatch(state, tokens[0], args, stop);
        if (stop) {
            break;
        }
        if (output.compare(0, 3, "ERR") == 0) {
            state.errors += 1;
        } else {
            state.valid += 1;
        }
        std::cout << output << "\n";
    }
    return 0;
}
