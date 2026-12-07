#include "app.hpp"

#include <iostream>

static bool isKnown(const std::string &cmd) {
    const char *names[11] = {
        "INIT", "SPAWN", "ENGAGE", "COVER", "STEP", "DESPAWN",
        "UNDO", "LIST", "QUERY", "RANK", "STATS",
    };
    for (int i = 0; i < 11; ++i) {
        if (cmd == names[i]) {
            return true;
        }
    }
    return false;
}

std::string dispatch(App &app, const std::string &cmd,
                     const std::vector<std::string> &args) {
    if (!isKnown(cmd)) {
        return "ERR UNKNOWN_CMD";
    }
    if (cmd != "INIT" && !app.init) {
        return "ERR NO_INIT";
    }
    if (cmd == "INIT") {
        return cmdInit(app, args);
    }
    if (cmd == "SPAWN") {
        return cmdSpawn(app, args);
    }
    if (cmd == "ENGAGE") {
        return cmdEngage(app, args);
    }
    if (cmd == "COVER") {
        return cmdCover(app, args);
    }
    if (cmd == "STEP") {
        return cmdStep(app, args);
    }
    if (cmd == "DESPAWN") {
        return cmdDespawn(app, args);
    }
    if (cmd == "UNDO") {
        return cmdUndo(app, args);
    }
    if (cmd == "LIST") {
        return cmdList(app, args);
    }
    if (cmd == "QUERY") {
        return cmdQuery(app, args);
    }
    if (cmd == "RANK") {
        return cmdRank(app, args);
    }
    return cmdStats(app, args);
}

int main() {
    App app;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> parts = tokenize(line);
        if (parts.empty()) {
            continue;
        }
        std::string cmd = tokenUpper(parts[0]);
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> args;
        for (std::size_t i = 1; i < parts.size(); ++i) {
            args.push_back(parts[i]);
        }
        std::cout << dispatch(app, cmd, args) << "\n";
    }
    return 0;
}
