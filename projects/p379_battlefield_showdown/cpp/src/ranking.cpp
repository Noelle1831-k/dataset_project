#include "app.hpp"

#include <algorithm>

static const int MAX_RANK = 500;

bool rankLess(const Unit &left, const Unit &right) {
    if (left.kills != right.kills) {
        return left.kills > right.kills;
    }
    if (left.hp != right.hp) {
        return left.hp > right.hp;
    }
    return left.uid < right.uid;
}

std::vector<Unit> sortedRank(const Arena &arena) {
    std::vector<Unit> ranked = arena.order;
    std::sort(ranked.begin(), ranked.end(), rankLess);
    return ranked;
}

std::vector<std::string> cmdRank(Arena &arena,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int limit = 0;
    if (!parseRanged(tokens[1], 1, MAX_RANK, limit)) {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<Unit> ranked = sortedRank(arena);
    int count = static_cast<int>(ranked.size());
    if (limit < count) {
        count = limit;
    }
    out.push_back("OK RANK " + std::to_string(count));
    int position = 0;
    while (position < count) {
        const Unit &unit = ranked[static_cast<std::size_t>(position)];
        out.push_back(std::to_string(position + 1) + " " + unit.uid + " "
                      + std::to_string(unit.kills) + " " + std::to_string(unit.hp)
                      + " " + std::to_string(unit.atk));
        position += 1;
    }
    return out;
}
