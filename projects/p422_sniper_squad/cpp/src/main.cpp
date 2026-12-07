// Command router and stdin -> stdout execution loop. EOF/QUIT exit 0.

#include "app.hpp"

#include <iostream>

namespace {

std::string upperWord(const std::string &word) {
    std::string out = word;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

StrVec dispatch(Game &game, const StrVec &toks) {
    std::string name = upperWord(toks[0]);
    if (name == "INIT") {
        return cmdInit(game, toks);
    }
    if (name == "SPAWN") {
        return cmdSpawn(game, toks);
    }
    if (name == "SHOT") {
        return cmdShot(game, toks);
    }
    if (name == "UNDO") {
        return cmdUndo(game, toks);
    }
    if (name == "QUERY") {
        return cmdQuery(game, toks);
    }
    if (name == "RANK") {
        return cmdRank(game, toks);
    }
    if (name == "STATUS") {
        return cmdStatus(game, toks);
    }
    if (name == "STATS") {
        return cmdStats(game, toks);
    }
    return StrVec{"ERR UNKNOWN_CMD"};
}

}  // namespace

int main() {
    Game game;
    std::vector<std::string> lines;
    std::string raw;
    bool stopped = false;
    while (!stopped && std::getline(std::cin, raw)) {
        StrVec toks = splitTokens(raw);
        if (toks.empty()) {
            continue;
        }
        if (upperWord(toks[0]) == "QUIT") {
            if (toks.size() != 1) {
                lines.push_back("ERR BAD_ARGS");
                continue;
            }
            lines.push_back("BYE");
            stopped = true;
            break;
        }
        StrVec produced = dispatch(game, toks);
        for (std::size_t i = 0; i < produced.size(); i += 1) {
            lines.push_back(produced[i]);
        }
    }
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        std::cout << lines[i] << '\n';
    }
    return 0;
}
