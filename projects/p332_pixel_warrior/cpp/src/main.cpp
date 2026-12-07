#include "app.hpp"

#include <iostream>

static const char *KNOWN[11] = {
    "INIT", "SPAWN", "STRIKE", "UPGRADE", "WAVE",
    "UNDO", "LIST", "TOP", "STATE", "STATS", "QUIT"
};

static bool isKnownVerb(const std::string &verb) {
    for (int i = 0; i < 11; ++i) {
        if (verb == KNOWN[i]) {
            return true;
        }
    }
    return false;
}

static Outcome runMutation(Game &game, UndoLog &log, const std::string &verb,
                           const std::vector<std::string> &args) {
    Snapshot saved = capture(game);
    Outcome result = failure("CMD");
    if (verb == "SPAWN") {
        result = spawnEnemy(game, args);
    } else if (verb == "STRIKE") {
        result = strikeEnemy(game, args);
    } else if (verb == "UPGRADE") {
        result = upgradeWeapon(game, args);
    } else {
        result = advanceWave(game, args);
    }
    if (!result.ok) {
        return result;
    }
    historyPush(log, saved, verb);
    return result;
}

static Outcome execute(Game &game, UndoLog &log,
                       const std::vector<std::string> &tokens) {
    const std::string &verb = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (!isKnownVerb(verb)) {
        return failure("CMD");
    }
    if (!game.started && verb != "INIT") {
        return failure("NOT_INIT");
    }
    if (verb == "INIT") {
        if (args.size() != 2) {
            return failure("ARG");
        }
        long long waves = 0;
        long long hp = 0;
        if (!parseInteger(args[0], waves) || !parseInteger(args[1], hp)) {
            return failure("ARG");
        }
        if (!inRange(waves, 1, 20) || !inRange(hp, 1, 100000)) {
            return failure("RANGE");
        }
        resetGame(game, waves, hp);
        historyClear(log);
        std::ostringstream out;
        out << "OK INIT wave=1 max_waves=" << waves << " hp=" << hp
            << " atk=" << game.atk << " score=0 coins=" << game.coins;
        std::vector<std::string> rows;
        rows.push_back(out.str());
        return success(rows);
    }
    if (verb == "SPAWN" || verb == "STRIKE" ||
        verb == "UPGRADE" || verb == "WAVE") {
        return runMutation(game, log, verb, args);
    }
    if (verb == "UNDO") {
        if (!args.empty()) {
            return failure("ARG");
        }
        Snapshot snap;
        std::string undone;
        if (!historyPop(log, snap, undone)) {
            return failure("EMPTY");
        }
        restoreGame(game, snap);
        std::ostringstream out;
        out << "OK UNDO cmd=" << undone << " wave=" << game.wave
            << " hp=" << game.hp << " score=" << game.score
            << " coins=" << game.coins;
        std::vector<std::string> rows;
        rows.push_back(out.str());
        return success(rows);
    }
    if (verb == "LIST") {
        return listEnemies(game, args);
    }
    if (verb == "TOP") {
        return topEnemies(game, args);
    }
    if (verb == "STATE") {
        if (!args.empty()) {
            return failure("ARG");
        }
        return stateLines(game, historyDepth(log));
    }
    if (verb == "STATS") {
        if (!args.empty()) {
            return failure("ARG");
        }
        return statsLines(game, historyDepth(log));
    }
    return success(std::vector<std::string>{"OK QUIT"});
}

int main() {
    Game game = makeGame();
    UndoLog log;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() > 1) {
                std::cout << "ERR ARG\n";
                continue;
            }
            std::cout << "OK QUIT\n";
            break;
        }
        Outcome result = execute(game, log, tokens);
        if (!result.ok) {
            std::cout << "ERR " << result.error << "\n";
            continue;
        }
        for (size_t i = 0; i < result.lines.size(); ++i) {
            std::cout << result.lines[i] << "\n";
        }
    }
    return 0;
}
