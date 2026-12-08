#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& reg, Journal& log)
    : registry(reg), journal(log) {}

string OperationEngine::initialize(const vector<string>& tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    i64 health = 0;
    i64 limit = 0;
    if (!parseInteger(tokens[1], 1, 9999, health) ||
        !parseInteger(tokens[2], 1, 500, limit)) {
        return "ERR BAD_ARG";
    }
    registry.reset(health, static_cast<int>(limit));
    journal.reset();
    return "OK INIT base_hp=" + to_string(health) +
           " max_ticks=" + to_string(limit);
}

string OperationEngine::registerSniper(const vector<string>& tokens) {
    if (!registry.inited) {
        return "ERR NOT_INIT";
    }
    if (tokens.size() != 5) {
        return "ERR SYNTAX";
    }
    string ident;
    if (!parseId(tokens[1], ident)) {
        return "ERR BAD_ID";
    }
    i64 laneValue = 0;
    if (!parseInteger(tokens[2], 1, 5, laneValue)) {
        return "ERR BAD_ARG";
    }
    string rifle;
    if (!parseRifle(tokens[3], rifle)) {
        return "ERR BAD_RIFLE";
    }
    i64 skillValue = 0;
    if (!parseInteger(tokens[4], 1, 100, skillValue)) {
        return "ERR BAD_ARG";
    }
    if (registry.hasId(ident)) {
        return "ERR DUP_ID";
    }
    Sniper sniper = buildSniper(ident, static_cast<int>(laneValue),
                                rifle, static_cast<int>(skillValue));
    journal.record(registry);
    registry.addSniper(sniper);
    return "OK REGISTER id=" + sniper.ident +
           " lane=" + to_string(sniper.lane) +
           " rifle=" + sniper.rifle +
           " ammo=" + to_string(sniper.ammo) +
           " damage=" + to_string(sniper.damage);
}

string OperationEngine::spawn(const vector<string>& tokens) {
    if (!registry.inited) {
        return "ERR NOT_INIT";
    }
    if (tokens.size() != 6) {
        return "ERR SYNTAX";
    }
    string ident;
    if (!parseId(tokens[1], ident)) {
        return "ERR BAD_ID";
    }
    i64 laneValue = 0;
    i64 hpValue = 0;
    i64 speedValue = 0;
    i64 rewardValue = 0;
    bool valid = parseInteger(tokens[2], 1, 5, laneValue) &&
                 parseInteger(tokens[3], 1, 300, hpValue) &&
                 parseInteger(tokens[4], 1, 30, speedValue) &&
                 parseInteger(tokens[5], 1, 500, rewardValue);
    if (!valid) {
        return "ERR BAD_ARG";
    }
    if (registry.hasId(ident)) {
        return "ERR DUP_ID";
    }
    Enemy enemy = buildEnemy(ident, static_cast<int>(laneValue),
                             static_cast<int>(hpValue),
                             static_cast<int>(speedValue),
                             static_cast<int>(rewardValue));
    journal.record(registry);
    registry.addEnemy(enemy);
    return "OK SPAWN id=" + enemy.ident +
           " lane=" + to_string(enemy.lane) +
           " hp=" + to_string(enemy.hp) +
           " speed=" + to_string(enemy.speed) +
           " reward=" + to_string(enemy.reward);
}

string OperationEngine::engage(const vector<string>& tokens) {
    if (!registry.inited) {
        return "ERR NOT_INIT";
    }
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    string sniperId;
    string enemyId;
    if (!parseId(tokens[1], sniperId) || !parseId(tokens[2], enemyId)) {
        return "ERR BAD_ID";
    }
    Sniper* sniper = registry.findSniper(sniperId);
    Enemy* enemy = registry.findEnemy(enemyId);
    if (sniper == nullptr || enemy == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (!enemy->active) {
        return "ERR TARGET_DOWN";
    }
    if (sniper->lane != enemy->lane) {
        return "ERR LANE_MISMATCH";
    }
    if (sniper->ammo <= 0) {
        return "ERR NO_AMMO";
    }
    if (enemy->progress > sniper->rangeLimit) {
        return "ERR OUT_OF_RANGE";
    }
    journal.record(registry);
    sniper->ammo -= 1;
    sniper->shots += 1;
    HitResult hit = applyHit(*enemy, sniper->damage);
    if (hit.killed) {
        sniper->kills += 1;
        sniper->score += enemy->reward;
        registry.eliminated += 1;
    }
    return "OK ENGAGE sniper=" + sniper->ident +
           " enemy=" + enemy->ident +
           " damage=" + to_string(sniper->damage) +
           " hp_left=" + to_string(hit.remaining) +
           " killed=" + (hit.killed ? "1" : "0") +
           " score=" + to_string(sniper->score) +
           " ammo=" + to_string(sniper->ammo);
}

string OperationEngine::step(const vector<string>& tokens) {
    if (!registry.inited) {
        return "ERR NOT_INIT";
    }
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    i64 tickValue = 0;
    if (!parseInteger(tokens[1], 1, 50, tickValue)) {
        return "ERR BAD_ARG";
    }
    int ticks = static_cast<int>(tickValue);
    if (registry.ticks + ticks > registry.maxTicks) {
        return "ERR TICK_LIMIT";
    }
    journal.record(registry);
    int breaches = 0;
    for (int tick = 0; tick < ticks; tick += 1) {
        registry.ticks += 1;
        for (auto& entry : registry.enemies) {
            Enemy& enemy = entry.second;
            if (!enemy.active) {
                continue;
            }
            enemy.progress += enemy.speed;
            if (enemy.progress < 100) {
                continue;
            }
            i64 damage = breachDamage(enemy);
            registry.baseHp = max<i64>(0, registry.baseHp - damage);
            enemy.active = false;
            registry.breached += 1;
            breaches += 1;
        }
    }
    return "OK STEP ticks=" + to_string(registry.ticks) +
           " breaches=" + to_string(breaches) +
           " base_hp=" + to_string(registry.baseHp) +
           " enemies=" + to_string(registry.activeEnemyCount());
}

string OperationEngine::rollback(const vector<string>& tokens) {
    if (!registry.inited) {
        return "ERR NOT_INIT";
    }
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    i64 stepsValue = 0;
    if (!parseInteger(tokens[1], 1, 200, stepsValue)) {
        return "ERR BAD_ARG";
    }
    if (!journal.rollback(registry, static_cast<int>(stepsValue))) {
        return "ERR ROLLBACK_RANGE";
    }
    return "OK ROLLBACK restored=" + to_string(stepsValue) +
           " ticks=" + to_string(registry.ticks) +
           " snipers=" + to_string(registry.snipers.size()) +
           " enemies=" + to_string(registry.activeEnemyCount());
}
