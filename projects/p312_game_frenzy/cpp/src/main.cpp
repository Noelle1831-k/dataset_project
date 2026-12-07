#include "app.hpp"

#include <iostream>

static std::string lowerText(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'A' && ch <= 'Z') {
            result[index] = static_cast<char>(ch - 'A' + 'a');
        }
    }
    return result;
}

static bool numericArgs(const std::vector<std::string> &args, std::vector<long long> &out) {
    out.clear();
    for (std::size_t index = 0; index < args.size(); index += 1) {
        long long value = 0;
        if (!parseInteger(args[index], value)) {
            return false;
        }
        out.push_back(value);
    }
    return true;
}

static std::string dispatchState(World &world, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    Fighter *fighter = world.find(args[0]);
    if (fighter == nullptr) {
        return "ERR ID";
    }
    std::string status = fighter->alive ? "alive" : "dead";
    return "OK STATE " + fighter->fid + " " + std::to_string(fighter->hp) + " " +
           std::to_string(fighter->maxHp) + " " + std::to_string(fighter->atk) + " " +
           std::to_string(fighter->defense) + " " + std::to_string(fighter->energy) + " " +
           std::to_string(fighter->score) + " " + std::to_string(fighter->kills) + " " + status;
}

static std::string dispatchQuery(World &world, const std::vector<std::string> &args) {
    if (args.empty()) {
        return "ERR ARGS";
    }
    std::string mode = lowerText(args[0]);
    if (mode == "hp") {
        if (args.size() != 3) {
            return "ERR ARGS";
        }
        std::vector<std::string> tail(args.begin() + 1, args.end());
        std::vector<long long> bounds;
        if (!numericArgs(tail, bounds)) {
            return "ERR ARGS";
        }
        long long low = bounds[0];
        long long high = bounds[1];
        if (low < 0 || high > 1000000000 || low > high) {
            return "ERR RANGE";
        }
        return queryScan(world, mode, low, high);
    }
    if (!queryKnownMode(mode)) {
        return "ERR MODE";
    }
    if (args.size() != 1) {
        return "ERR ARGS";
    }
    return queryScan(world, mode, 0, 0);
}

static bool singleInteger(const std::vector<std::string> &args, long long &out) {
    if (args.size() != 1) {
        return false;
    }
    return parseInteger(args[0], out);
}

static std::string dispatchCommandImpl(World &world, const std::vector<std::string> &tokens,
                                       bool &shouldQuit) {
    std::string verb = lowerText(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    shouldQuit = false;
    if (verb == "quit") {
        shouldQuit = true;
        return "";
    }
    if (verb == "init") {
        if (args.size() != 2) {
            return "ERR ARGS";
        }
        std::vector<long long> values;
        if (!numericArgs(args, values)) {
            return "ERR ARGS";
        }
        return cmdInit(world, values[0], values[1]);
    }
    if (verb == "add") {
        if (args.size() != 4) {
            return "ERR ARGS";
        }
        std::vector<std::string> tail(args.begin() + 1, args.end());
        std::vector<long long> values;
        if (!numericArgs(tail, values)) {
            return "ERR ARGS";
        }
        return cmdAdd(world, args[0], values[0], values[1], values[2]);
    }
    if (verb == "act") {
        if (args.size() != 3) {
            return "ERR ARGS";
        }
        return cmdAct(world, args[0], args[1], lowerText(args[2]));
    }
    if (verb == "step") {
        long long value = 0;
        if (!singleInteger(args, value)) {
            return "ERR ARGS";
        }
        return cmdStep(world, value);
    }
    if (verb == "undo") {
        long long value = 0;
        if (!singleInteger(args, value)) {
            return "ERR ARGS";
        }
        if (value < 0) {
            return "ERR RANGE";
        }
        return runUndo(world, value);
    }
    if (verb == "unlock") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        return cmdUnlock(world, lowerText(args[0]));
    }
    if (verb == "state") {
        return dispatchState(world, args);
    }
    if (verb == "query") {
        return dispatchQuery(world, args);
    }
    if (verb == "rank") {
        long long value = 0;
        if (!singleInteger(args, value)) {
            return "ERR ARGS";
        }
        if (value < 1 || value > 1000) {
            return "ERR RANGE";
        }
        return rankRun(world, value);
    }
    if (verb == "stats") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return summarize(world);
    }
    return "ERR CMD";
}

std::string dispatchCommand(World &world, const std::vector<std::string> &tokens) {
    bool shouldQuit = false;
    return dispatchCommandImpl(world, tokens, shouldQuit);
}

int main(void) {
    World world;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool shouldQuit = false;
        std::string result = dispatchCommandImpl(world, tokens, shouldQuit);
        if (shouldQuit) {
            break;
        }
        std::cout << result << "\n";
    }
    return 0;
}
