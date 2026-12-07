#include "app.hpp"

std::string handleCommand(GameState &state, History &history,
                          const std::string &command,
                          const std::vector<std::string> &args) {
    if (command == "INIT") {
        if (!requireArity(args, 1)) {
            return "ERR SYNTAX";
        }
        int count = 0;
        if (!parseUint(args[0], count) || count < 1 || count > MAX_PROV) {
            return "ERR ARG";
        }
        state = newGame(count);
        clearHistory(history);
        return "OK INIT " + std::to_string(count);
    }
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (command == "RECRUIT") {
        if (!requireArity(args, 2)) {
            return "ERR SYNTAX";
        }
        int pid = 0;
        int units = 0;
        if (!parseUint(args[0], pid) || !parseUint(args[1], units)) {
            return "ERR ARG";
        }
        return recruit(state, history, pid, units);
    }
    if (command == "ATTACK") {
        if (!requireArity(args, 3)) {
            return "ERR SYNTAX";
        }
        int source = 0;
        int target = 0;
        int units = 0;
        if (!parseUint(args[0], source) || !parseUint(args[1], target) ||
            !parseUint(args[2], units)) {
            return "ERR ARG";
        }
        return attack(state, history, source, target, units);
    }
    if (command == "FORTIFY") {
        if (!requireArity(args, 2)) {
            return "ERR SYNTAX";
        }
        int pid = 0;
        int points = 0;
        if (!parseUint(args[0], pid) || !parseUint(args[1], points)) {
            return "ERR ARG";
        }
        return fortify(state, history, pid, points);
    }
    if (command == "QUERY") {
        return dispatchQuery(state, args);
    }
    if (command == "RANK") {
        if (!requireArity(args, 1)) {
            return "ERR SYNTAX";
        }
        int k = 0;
        if (!parseUint(args[0], k)) {
            return "ERR ARG";
        }
        return rankCommand(state, k);
    }
    if (command == "STATS") {
        return args.empty() ? statsCommand(state) : "ERR SYNTAX";
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        if (!undoHistory(history, state)) {
            return "ERR NOUNDO";
        }
        return "OK UNDO " + std::to_string(state.turns);
    }
    return "ERR SYNTAX";
}

int main() {
    GameState state;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string command;
        std::vector<std::string> args;
        parseCommand(line, command, args);
        if (command.empty()) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        std::string output;
        try {
            output = handleCommand(state, history, command, args);
        } catch (...) {
            output = "ERR SYNTAX";
        }
        if (!output.empty()) {
            std::cout << output << "\n";
        }
    }
    return 0;
}
