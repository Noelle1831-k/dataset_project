#include "common.hpp"
using namespace std;
using namespace engine;

void OperationEngine::snapshot() { journal.record(state, registry.enemies); }

Result OperationEngine::init(const map<string, string> &pairs) {
    if (!validateKeys(pairs, {"level", "hp", "ammo", "score"})) return failure(Status::Syntax);
    i64 level = 0, hp = 0, ammo = 0, score = 0;
    if (!decodeInt(pairs.at("level"), 1, 20, level) || !decodeInt(pairs.at("hp"), 10, 500, hp) ||
        !decodeInt(pairs.at("ammo"), 1, 999, ammo) || !decodeInt(pairs.at("score"), 0, 999999, score)) {
        return failure(Status::Range);
    }
    if (state.initialized) return failure(Status::AlreadyInit);
    state = freshState(level, hp, ammo, score);
    registry.replace(spawnEnemies(level));
    journal.clear();
    ostringstream line;
    line << "OK INIT level=" << level << " enemies=" << registry.count() << " hp=" << hp
         << " ammo=" << ammo << " score=" << score << " pos=0,0 turn=0";
    return Result{Status::Ok, {line.str()}};
}

Result OperationEngine::move(const map<string, string> &pairs) {
    if (!validateKeys(pairs, {"dir"}, {"steps"})) return failure(Status::Syntax);
    if (!state.initialized) return failure(Status::NotInit);
    string direction = lowerCopy(pairs.at("dir"));
    i64 dx = 0, dy = 0;
    if (!directionDelta(direction, dx, dy)) return failure(Status::Range);
    i64 steps = 0;
    if (!decodeInt(pairs.count("steps") ? pairs.at("steps") : "1", 1, 3, steps)) return failure(Status::Range);
    snapshot();
    state.x = clampInt(state.x + dx * steps, 0, 7);
    state.y = clampInt(state.y + dy * steps, 0, 7);
    ++state.turn;
    ++state.moves;
    ostringstream line;
    line << "OK MOVE dir=" << direction << " steps=" << steps << " pos=" << state.x << "," << state.y
         << " turn=" << state.turn;
    return Result{Status::Ok, {line.str()}};
}

Result OperationEngine::engage(const map<string, string> &pairs) {
    if (!validateKeys(pairs, {"target", "weapon"})) return failure(Status::Syntax);
    if (!state.initialized) return failure(Status::NotInit);
    i64 targetId = 0, base = 0, cost = 0;
    string weapon = lowerCopy(pairs.at("weapon"));
    if (!decodeInt(pairs.at("target"), 1, 99, targetId) || !weaponSpec(weapon, base, cost)) {
        return failure(Status::Range);
    }
    Enemy *enemy = registry.get(targetId);
    if (enemy == nullptr) return failure(Status::NotFound);
    if (enemy->status != "alive") return failure(Status::Dead);
    if (state.ammo < cost) return failure(Status::Ammo);
    snapshot();
    i64 damage = base + state.damageLevel * 5;
    i64 actual = std::min(damage, enemy->hp);
    enemy->hp -= actual;
    state.damageDealt += actual;
    state.ammo -= cost;
    ++state.turn;
    if (enemy->hp == 0) {
        enemy->status = "dead";
        ++state.kills;
        state.score += enemy->bounty;
    }
    ostringstream line;
    line << "OK ENGAGE target=" << targetId << " weapon=" << weapon << " damage=" << actual
         << " hp_left=" << enemy->hp << " status=" << enemy->status << " score=" << state.score
         << " ammo=" << state.ammo << " turn=" << state.turn;
    return Result{Status::Ok, {line.str()}};
}

Result OperationEngine::upgrade(const map<string, string> &pairs) {
    if (!validateKeys(pairs, {"ability"})) return failure(Status::Syntax);
    if (!state.initialized) return failure(Status::NotInit);
    string ability = lowerCopy(pairs.at("ability"));
    if (!isAbility(ability)) return failure(Status::Range);
    i64 level = upgradeLevel(state, ability);
    if (level >= 5) return failure(Status::Range);
    i64 cost = upgradeCost(ability, level);
    if (state.score < cost) return failure(Status::Score);
    snapshot();
    state.score -= cost;
    i64 newLevel = 0;
    applyUpgrade(state, ability, newLevel);
    ++state.upgrades;
    ++state.turn;
    ostringstream line;
    line << "OK UPGRADE ability=" << ability << " level=" << newLevel << " cost=" << cost
         << " score=" << state.score << " ammo=" << state.ammo << " turn=" << state.turn;
    return Result{Status::Ok, {line.str()}};
}

Result OperationEngine::rollback(const map<string, string> &pairs) {
    if (!pairs.empty()) return failure(Status::Syntax);
    if (!state.initialized) return failure(Status::NotInit);
    Snapshot snapshot;
    if (!journal.undo(snapshot)) return failure(Status::Empty);
    state = snapshot.state;
    registry.replace(std::move(snapshot.enemies));
    ostringstream line;
    line << "OK ROLLBACK turn=" << state.turn << " score=" << state.score
         << " depth=" << journal.depth();
    return Result{Status::Ok, {line.str()}};
}
