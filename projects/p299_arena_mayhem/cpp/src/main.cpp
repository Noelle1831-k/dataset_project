#include "app.hpp"

#include <iostream>

static const int MAX_DIM = 64;

static std::vector<std::string> doState(const Arena &arena) {
    std::vector<std::string> out;
    out.push_back("OK STATE " + std::to_string(arena.tick) + " " + std::to_string(arena.fighters.size())
                  + " " + std::to_string(arena.aliveCount()) + " " + std::to_string(arena.sumHp())
                  + " " + std::to_string(arena.sumArmor()) + " " + std::to_string(arena.kills));
    return out;
}

static std::vector<std::string> runLine(Arena &arena, History &history, const std::vector<std::string> &tokens) {
    std::string cmd = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        requireArity(args, 2);
        int width = parseBounded(args[0], 1, MAX_DIM);
        int height = parseBounded(args[1], 1, MAX_DIM);
        arena.reset(width, height);
        history.clear();
        std::vector<std::string> out;
        out.push_back("OK INIT " + std::to_string(width) + " " + std::to_string(height));
        return out;
    }
    if (cmd == "ADD") {
        return doAdd(arena, history, args);
    }
    if (cmd == "MOVE") {
        return doMove(arena, history, args);
    }
    if (cmd == "ATTACK") {
        return doAttack(arena, history, args);
    }
    if (cmd == "PICKUP") {
        return doPickup(arena, history, args);
    }
    if (cmd == "UNDO") {
        return doUndo(arena, history, args);
    }
    if (cmd == "QUERY") {
        return doQuery(arena, args);
    }
    if (cmd == "STATE") {
        requireArity(args, 0);
        return doState(arena);
    }
    if (cmd == "STATS") {
        requireArity(args, 0);
        return doStats(arena);
    }
    throw CmdError{"CMD"};
}

int main(void) {
    Arena arena;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        std::string cmd = tokens[0];
        if (cmd == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << "ERR SYNTAX\n";
                continue;
            }
            std::cout << "OK BYE\n";
            return 0;
        }
        if (cmd != "INIT" && !arena.ready) {
            std::cout << "ERR STATE\n";
            continue;
        }
        try {
            std::vector<std::string> out = runLine(arena, history, tokens);
            for (std::size_t i = 0; i < out.size(); i += 1) {
                std::cout << out[i] << "\n";
            }
        } catch (const CmdError &err) {
            std::cout << "ERR " << err.code << "\n";
        } catch (...) {
            std::cout << "ERR CMD\n";
        }
    }
    return 0;
}
