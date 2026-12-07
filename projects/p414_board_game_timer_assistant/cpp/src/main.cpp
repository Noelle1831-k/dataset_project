#include "app.hpp"

static std::string dispatch(GameState &state, History &history, const std::string &command,
                            const std::vector<std::string> &args) {
    if (command == "INIT") {
        return do_init(state, history, args);
    }
    if (!state.initialized) {
        return "ERR NO_INIT";
    }
    if (command == "NAME") {
        return do_name(state, history, args);
    }
    if (command == "TICK") {
        return do_tick(state, history, args);
    }
    if (command == "PAUSE") {
        return do_pause(state, history, args);
    }
    if (command == "RESUME") {
        return do_resume(state, history, args);
    }
    if (command == "NEXT") {
        return do_next(state, history, args);
    }
    if (command == "UNDO") {
        return do_undo(state, history, args);
    }
    if (command == "STATUS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return format_status(state, history);
    }
    if (command == "RANK") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return format_rank(state);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return format_stats(state);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    GameState state;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        ParsedCommand parsed = parse_command(line);
        if (!parsed.valid) {
            continue;
        }
        if (parsed.command == "QUIT") {
            break;
        }
        std::cout << dispatch(state, history, parsed.command, parsed.args) << "\n";
    }
    return 0;
}
