// Undo stack: record action inverses and replay them in LIFO order.

#include "app.hpp"

void pushSpawn(Game &game, int id) {
    HistoryRec record;
    record.kind = 1;
    record.id = id;
    record.hp = 0;
    record.shots = 0;
    record.hits = 0;
    record.score = 0;
    record.gscore = game.score;
    record.gshots = game.shots;
    record.ghits = game.hits;
    game.history.push_back(record);
}

void pushShot(Game &game, const Target &target) {
    HistoryRec record;
    record.kind = 2;
    record.id = target.id;
    record.hp = target.hp;
    record.shots = target.shots;
    record.hits = target.hits;
    record.score = target.score;
    record.gscore = game.score;
    record.gshots = game.shots;
    record.ghits = game.hits;
    game.history.push_back(record);
}

StrVec cmdUndo(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 1) {
        return StrVec{"ERR BAD_ARGS"};
    }
    if (game.history.empty()) {
        return StrVec{"ERR EMPTY_STACK"};
    }
    HistoryRec record = game.history.back();
    game.history.pop_back();
    if (record.kind == 1) {
        removeTarget(game, record.id);
        return StrVec{"OK UNDO SPAWN " + std::to_string(record.id)};
    }
    Target *target = findTarget(game, record.id);
    if (target == nullptr) {
        return StrVec{"ERR NO_TARGET"};
    }
    target->hp = record.hp;
    target->shots = record.shots;
    target->hits = record.hits;
    target->score = record.score;
    game.score = record.gscore;
    game.shots = record.gshots;
    game.hits = record.ghits;
    return StrVec{"OK UNDO SHOT " + std::to_string(record.id)};
}
