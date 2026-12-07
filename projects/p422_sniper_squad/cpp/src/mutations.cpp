// State transitions: INIT, SPAWN and SHOT with invariant checks.

#include "app.hpp"

StrVec cmdInit(Game &game, const StrVec &toks) {
    if (game.ready) {
        return StrVec{"ERR ALREADY_INIT"};
    }
    if (toks.size() != 4) {
        return StrVec{"ERR BAD_ARGS"};
    }
    if (!parseName(toks[1])) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int capacity = 0;
    if (!parseIntStrict(toks[2], capacity) || !inRange(capacity, 1, MAX_CAP)) {
        return StrVec{"ERR RANGE"};
    }
    int xp = 0;
    if (!parseIntStrict(toks[3], xp) || !inRange(xp, 0, 100000)) {
        return StrVec{"ERR RANGE"};
    }
    game.ready = true;
    game.mission = toks[1];
    game.capacity = capacity;
    game.baseXp = xp;
    return StrVec{"OK INIT " + game.mission + " cap=" + std::to_string(capacity) +
                  " xp=" + std::to_string(xp)};
}

StrVec cmdSpawn(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 6) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int id = 0;
    if (!parseIntStrict(toks[1], id) || !inRange(id, 1, MAX_TARGETS)) {
        return StrVec{"ERR BAD_ID"};
    }
    if (!parseName(toks[2])) {
        return StrVec{"ERR BAD_ARGS"};
    }
    int dist = 0;
    if (!parseIntStrict(toks[3], dist) || !inRange(dist, 1, 5000)) {
        return StrVec{"ERR RANGE"};
    }
    int priority = 0;
    if (!parseIntStrict(toks[4], priority) || !inRange(priority, 1, 5)) {
        return StrVec{"ERR RANGE"};
    }
    int hp = 0;
    if (!parseIntStrict(toks[5], hp) || !inRange(hp, 1, 500)) {
        return StrVec{"ERR RANGE"};
    }
    if (findTarget(game, id) != nullptr) {
        return StrVec{"ERR DUP_ID"};
    }
    if (isFull(game)) {
        return StrVec{"ERR CAPACITY"};
    }
    Target fresh;
    fresh.id = id;
    fresh.name = toks[2];
    fresh.dist = dist;
    fresh.priority = priority;
    fresh.hp = hp;
    fresh.maxHp = hp;
    fresh.shots = 0;
    fresh.hits = 0;
    fresh.score = 0;
    addTarget(game, fresh);
    pushSpawn(game, id);
    return StrVec{"OK SPAWN " + std::to_string(id)};
}

int shotScore(int dist, int priority, int acc, int rng, int wind) {
    int rangePen = 0;
    if (dist > rng) {
        rangePen = ((dist - rng) / 50) * 6;
    }
    int windPen = std::abs(wind) * 2;
    return acc - rangePen - windPen + priority * 4;
}

StrVec cmdShot(Game &game, const StrVec &toks) {
    if (!game.ready) {
        return StrVec{"ERR NO_INIT"};
    }
    if (toks.size() != 4) {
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
    int ridx = rifleIndex(toks[2]);
    if (ridx < 0) {
        return StrVec{"ERR BAD_RIFLE"};
    }
    int wind = 0;
    if (!parseIntStrict(toks[3], wind)) {
        return StrVec{"ERR BAD_ARGS"};
    }
    if (!inRange(wind, -20, 20)) {
        return StrVec{"ERR RANGE"};
    }
    if (target->hp <= 0) {
        return StrVec{"ERR DEAD_TARGET"};
    }
    const Rifle &rifle = RIFLES[ridx];
    int hitScore = shotScore(target->dist, target->priority, rifle.acc, rifle.rng, wind);
    pushShot(game, *target);
    game.shots += 1;
    target->shots += 1;
    if (hitScore < HIT_THRESHOLD) {
        return StrVec{"MISS " + std::to_string(id) + " score=" + std::to_string(target->score)};
    }
    game.hits += 1;
    target->hits += 1;
    int dmg = rifle.dmg + hitScore / 10;
    target->hp -= dmg;
    bool killed = false;
    if (target->hp <= 0) {
        target->hp = 0;
        killed = true;
        target->score += hitScore + KILL_BONUS;
        game.score += hitScore + KILL_BONUS;
    } else {
        target->score += hitScore;
        game.score += hitScore;
    }
    if (killed) {
        return StrVec{"KILL " + std::to_string(id) + " dmg=" + std::to_string(dmg) +
                      " score=" + std::to_string(target->score) +
                      " bonus=" + std::to_string(KILL_BONUS)};
    }
    return StrVec{"HIT " + std::to_string(id) + " dmg=" + std::to_string(dmg) +
                  " hp=" + std::to_string(target->hp) + " score=" + std::to_string(target->score)};
}
