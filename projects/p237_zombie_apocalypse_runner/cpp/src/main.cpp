#include "app.hpp"

#include <iostream>
#include <string>

namespace {
bool isMutating(const std::string &verb) {
    return verb == "INIT" || verb == "MOVE" || verb == "ACT" ||
           verb == "STEP" || verb == "EXTRACT";
}

std::string dispatch(World &world, const std::vector<std::string> &tokens) {
    std::string verb = parseCommand(tokens);
    if (isMutating(verb)) {
        pushSnapshot(world);
        try {
            if (verb == "INIT") {
                return cmdInit(world, tokens);
            }
            if (verb == "MOVE") {
                return cmdMove(world, tokens);
            }
            if (verb == "ACT") {
                return cmdAct(world, tokens);
            }
            if (verb == "STEP") {
                return cmdStep(world, tokens);
            }
            return cmdExtract(world, tokens);
        } catch (const AppError &) {
            discardSnapshot(world);
            throw;
        }
    }
    if (verb == "UNDO") {
        return cmdUndo(world, tokens);
    }
    if (verb == "STATE") {
        return cmdState(world, tokens);
    }
    if (verb == "QUERY") {
        return cmdQuery(world, tokens);
    }
    if (verb == "RANK") {
        return cmdRank(world, tokens);
    }
    if (verb == "STATS") {
        return cmdStats(world, tokens);
    }
    throw AppError{"CMD"};
}

std::string run() {
    World world;
    std::vector<std::string> out;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        if (upperToken(tokens[0]) == "QUIT") {
            break;
        }
        try {
            out.push_back(dispatch(world, tokens));
        } catch (const AppError &err) {
            out.push_back("ERR " + err.code);
        }
    }
    std::string joined;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (i > 0) {
            joined += "\n";
        }
        joined += out[i];
    }
    return joined;
}
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string result = run();
    if (!result.empty()) {
        std::cout << result << "\n";
    }
    return 0;
}
