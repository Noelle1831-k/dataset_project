// Filtering, range scans and per-target inspection.

#include "app.hpp"

namespace {

std::string targetLine(const Target &target) {
    return std::to_string(target.id) + " " + target.name + " " + std::to_string(target.dist) +
           " " + std::to_string(target.priority) + " " + std::to_string(target.hp) + " " +
           std::to_string(target.score);
}

bool nearer(const Target *left, const Target *right) {
    if (left->dist != right->dist) {
        return left->dist < right->dist;
    }
    return left->id < right->id;
}

}  // namespace

StrVec cmdQuery(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 3) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int lo = 0;
    int hi = 0;
    if (!parseIntStrict(toks[1], lo) || !parseIntStrict(toks[2], hi)) {
        return StrVec{"ERR BAD_ARGS"};
    }
    if (!inRange(lo, 0, 10000) || !inRange(hi, 0, 10000)) {
        return StrVec{"ERR RANGE"};
    }
    if (lo > hi) {
        return StrVec{"ERR RANGE"};
    }
    std::vector<const Target *> rows;
    for (std::size_t i = 0; i < game.targets.size(); i += 1) {
        const Target &target = game.targets[i];
        if (target.dist >= lo && target.dist <= hi) {
            rows.push_back(&target);
        }
    }
    std::sort(rows.begin(), rows.end(), nearer);
    StrVec out;
    out.push_back("COUNT " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(targetLine(*rows[i]));
    }
    return out;
}

StrVec cmdStatus(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 2) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int id = 0;
    if (!parseIntStrict(toks[1], id) || !inRange(id, 1, MAX_TARGETS)) {
        return StrVec{"ERR BAD_ID"};
    }
    Target *target = findTarget(game, id);
    if (target == nullptr) {
        return StrVec{"ERR NO_TARGET"};
    }
    std::string state = "ACTIVE";
    if (target->hp <= 0) {
        state = "KILLED";
    }
    std::string line = std::to_string(target->id) + " " + target->name + " " +
                       std::to_string(target->dist) + " " + std::to_string(target->priority) +
                       " " + std::to_string(target->hp) + " " + std::to_string(target->shots) +
                       " " + std::to_string(target->hits) + " " + std::to_string(target->score) +
                       " " + state;
    return StrVec{line};
}
