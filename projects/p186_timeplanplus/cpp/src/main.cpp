#include "app.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

static std::string arityError() {
    return "ERR BAD_ARGS";
}

static std::string commandPlan(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return arityError();
    }
    int budget = 0;
    std::string code = parseBounded(args[0], 1, 100000, budget);
    if (!code.empty()) {
        return "ERR " + code;
    }
    return formatPlan(state, budget);
}

static std::string commandTop(AppState &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return arityError();
    }
    int limit = 0;
    std::string code = parseBounded(args[0], 1, 1000, limit);
    if (!code.empty()) {
        return "ERR " + code;
    }
    return formatTop(state, limit);
}

static std::string commandStats(AppState &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return arityError();
    }
    return formatStats(state);
}

static std::string commandUndo(AppState &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return arityError();
    }
    return doUndo(state);
}

static std::string commandRedo(AppState &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return arityError();
    }
    return doRedo(state);
}

std::string runCommand(AppState &state, const std::vector<std::string> &tokens) {
    const std::string verb = tokens[0];
    const std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    std::string output;
    if (verb == "ADD_TASK") {
        pushSnapshot(state);
        output = doAdd(state, args);
    } else if (verb == "UPD_TASK") {
        pushSnapshot(state);
        output = doUpd(state, args);
    } else if (verb == "DEL_TASK") {
        pushSnapshot(state);
        output = doDel(state, args);
    } else if (verb == "LOG") {
        pushSnapshot(state);
        output = doLog(state, args);
    } else if (verb == "HABIT") {
        pushSnapshot(state);
        output = doHabit(state, args);
    } else if (verb == "PLAN") {
        return commandPlan(state, args);
    } else if (verb == "TOP") {
        return commandTop(state, args);
    } else if (verb == "STATS") {
        return commandStats(state, args);
    } else if (verb == "UNDO") {
        return commandUndo(state, args);
    } else if (verb == "REDO") {
        return commandRedo(state, args);
    } else {
        return "ERR BAD_CMD";
    }
    if (output.compare(0, 4, "ERR ") == 0) {
        Snapshot snapshot = state.undo.back();
        state.undo.pop_back();
        restoreSnapshot(state, snapshot);
    } else {
        state.redo.clear();
    }
    return output;
}

int main() {
    AppState state = newState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << arityError() << "\n";
                continue;
            }
            break;
        }
        std::cout << runCommand(state, tokens) << "\n";
    }
    return 0;
}
