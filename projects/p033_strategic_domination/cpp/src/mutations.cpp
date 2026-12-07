#include "app.hpp"

std::string recruit(GameState &state, History &history, int pid, int units) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (!validId(state, pid)) {
        return "ERR ID";
    }
    Province *province = getProvince(state, pid);
    if (province->owner != 'P') {
        return "ERR OWN";
    }
    if (units < 1) {
        return "ERR ARG";
    }
    int capacity = 20 + 3 * province->value;
    if (province->garrison + units > capacity) {
        return "ERR CAPACITY";
    }
    int goldCost = units * 3;
    int manpowerCost = units * 2;
    if (state.gold < goldCost) {
        return "ERR GOLD";
    }
    if (state.manpower < manpowerCost) {
        return "ERR MANPOWER";
    }
    recordHistory(history, state);
    province->garrison += units;
    state.gold -= goldCost;
    state.manpower -= manpowerCost;
    state.turns += 1;
    return "OK RECRUIT " + std::to_string(pid) + " " +
           std::to_string(province->garrison) + " " +
           std::to_string(state.gold) + " " + std::to_string(state.manpower);
}

std::string attack(GameState &state, History &history, int sourceId,
                   int targetId, int units) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (!validId(state, sourceId) || !validId(state, targetId)) {
        return "ERR ID";
    }
    if (sourceId == targetId) {
        return "ERR SELF";
    }
    Province *source = getProvince(state, sourceId);
    Province *target = getProvince(state, targetId);
    if (source->owner != 'P') {
        return "ERR OWN";
    }
    if (target->owner == 'P') {
        return "ERR TARGET";
    }
    if (units < 1 || source->garrison - units < 1) {
        return "ERR TROOPS";
    }
    recordHistory(history, state);
    int attackPower = units * ATK[source->terrain] + 5 * source->value;
    int defensePower = target->garrison * DEF[target->terrain] +
                       30 * target->fort;
    source->garrison -= units;
    state.turns += 1;
    if (attackPower > defensePower) {
        int survivors = units - defensePower / 150;
        if (survivors < 1) {
            survivors = 1;
        }
        target->owner = 'P';
        target->garrison = survivors;
        target->fort = 0;
        return "ATTACK WIN " + std::to_string(targetId) + " " +
               std::to_string(survivors) + " " +
               std::to_string(source->garrison);
    }
    int losses = attackPower / 150;
    if (losses < 1) {
        losses = 1;
    }
    target->garrison -= losses;
    if (target->garrison < 1) {
        target->garrison = 1;
    }
    return "ATTACK LOSS " + std::to_string(targetId) + " " +
           std::to_string(target->garrison) + " " +
           std::to_string(source->garrison);
}

std::string fortify(GameState &state, History &history, int pid, int points) {
    if (state.n <= 0) {
        return "ERR STATE";
    }
    if (!validId(state, pid)) {
        return "ERR ID";
    }
    Province *province = getProvince(state, pid);
    if (province->owner != 'P') {
        return "ERR OWN";
    }
    if (points < 1) {
        return "ERR ARG";
    }
    if (province->fort + points > 100) {
        return "ERR LIMIT";
    }
    int cost = points * 5;
    if (state.gold < cost) {
        return "ERR GOLD";
    }
    recordHistory(history, state);
    province->fort += points;
    state.gold -= cost;
    state.turns += 1;
    return "OK FORTIFY " + std::to_string(pid) + " " +
           std::to_string(province->fort) + " " + std::to_string(state.gold);
}
