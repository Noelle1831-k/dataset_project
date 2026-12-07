// Deterministic ranking: score descending, identifier ascending.

#include "app.hpp"

namespace {

bool higher(const Target *left, const Target *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return left->id < right->id;
}

}  // namespace

StrVec cmdRank(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 2) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int k = 0;
    if (!parseIntStrict(toks[1], k) || !inRange(k, 1, MAX_RANK)) {
        return StrVec{"ERR RANGE"};
    }
    std::vector<const Target *> rows;
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        rows.push_back(&game.targets[i]);
    }
    std::sort(rows.begin(), rows.end(), higher);
    StrVec out;
    int count = 0;
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        if (count >= k) {
            break;
        }
        count += 1;
        out.push_back(std::to_string(count) + " " + std::to_string(rows[i]->id) + " " +
                      rows[i]->name + " " + std::to_string(rows[i]->score));
    }
    out.insert(out.begin(), "RANK " + std::to_string(count));
    return out;
}
