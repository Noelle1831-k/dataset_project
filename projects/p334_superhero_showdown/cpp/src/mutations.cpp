#include "app.hpp"

static bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

std::string add_command(Store &store, History &history,
                        const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ERR ARG";
    }
    if (!valid_token(tokens[1]) || !valid_token(tokens[2])) {
        return "ERR ARG";
    }
    ParseResult power = parse_bounded(tokens[3], 0, 9999);
    if (!power.ok()) {
        return "ERR " + power.code;
    }
    ParseResult energy = parse_bounded(tokens[4], 0, 999);
    if (!energy.ok()) {
        return "ERR " + energy.code;
    }
    if (get_hero(store, tokens[1]) != nullptr) {
        return "ERR DUP";
    }
    if (hero_count(store) >= 256) {
        return "ERR FULL";
    }
    history_record(history, store);
    add_hero(store, make_hero(tokens[1], tokens[2], power.value, energy.value));
    return "OK ADD " + tokens[1];
}

static bool training_values(Hero *hero, const std::vector<std::string> &tokens,
                            long long &power, long long &energy) {
    if (tokens.size() != 4 || !valid_token(tokens[1])) {
        return false;
    }
    ParseResult dp = parse_bounded(tokens[2], -999, 999);
    if (!dp.ok()) {
        return false;
    }
    ParseResult de = parse_bounded(tokens[3], -999, 999);
    if (!de.ok()) {
        return false;
    }
    power = hero->power + dp.value;
    energy = hero->energy + de.value;
    return in_range(power, 0, 9999) && in_range(energy, 0, 999);
}

std::string train_command(Store &store, History &history,
                          const std::vector<std::string> &tokens) {
    if (tokens.size() < 2 || !valid_token(tokens[1])) {
        return "ERR ARG";
    }
    Hero *hero = get_hero(store, tokens[1]);
    if (hero == nullptr) {
        return "ERR NO_HERO";
    }
    if (!hero->active) {
        return "ERR INACTIVE";
    }
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    ParseResult dp = parse_bounded(tokens[2], -999, 999);
    if (!dp.ok()) {
        return "ERR " + dp.code;
    }
    ParseResult de = parse_bounded(tokens[3], -999, 999);
    if (!de.ok()) {
        return "ERR " + de.code;
    }
    long long power = 0;
    long long energy = 0;
    if (!training_values(hero, tokens, power, energy)) {
        return "ERR RANGE";
    }
    history_record(history, store);
    hero->power = power;
    hero->energy = energy;
    return "OK TRAIN " + hero->id + " " + std::to_string(hero->power) +
        " " + std::to_string(hero->energy);
}

static int combo_count(long long energy) {
    int combo = 0;
    long long remaining = energy;
    while (combo < 5 && remaining >= 10) {
        combo += 1;
        remaining -= 10;
    }
    return combo;
}

static std::string knockout(Hero *hero) {
    if (hero->losses >= 3 && hero->active) {
        hero->active = false;
        return " KO " + hero->id;
    }
    return "";
}

std::string fight_command(Store &store, History &history,
                          const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    Hero *attacker = valid_token(tokens[1]) ? get_hero(store, tokens[1]) : nullptr;
    Hero *defender = valid_token(tokens[2]) ? get_hero(store, tokens[2]) : nullptr;
    if (attacker == nullptr || defender == nullptr) {
        return "ERR NO_HERO";
    }
    if (attacker->id == defender->id) {
        return "ERR SAME_HERO";
    }
    if (!attacker->active || !defender->active) {
        return "ERR INACTIVE";
    }
    if (attacker->energy <= 0 || defender->energy <= 0) {
        return "ERR EXHAUSTED";
    }
    int combo = combo_count(attacker->energy);
    long long strike = attacker->power * 10 + attacker->energy * 3 +
        combo * 40 + attacker->streak * 30;
    long long guard = defender->power * 8 + defender->energy * 2 + 120;
    history_record(history, store);
    long long damage = 0;
    Hero *winner = nullptr;
    if (strike > guard) {
        long long margin = strike - guard;
        damage = margin / 10 + combo * 5 + 1;
        attacker->wins += 1;
        attacker->streak += 1;
        attacker->score += damage + attacker->streak * 2;
        attacker->energy -= std::min(attacker->energy, 10LL + combo * 2);
        defender->losses += 1;
        defender->streak = 0;
        defender->energy -= std::min(defender->energy, damage / 2);
        winner = attacker;
    } else {
        long long margin = guard - strike;
        damage = margin / 10 + combo * 3 + 1;
        defender->wins += 1;
        defender->streak += 1;
        defender->score += damage + defender->streak * 2;
        defender->energy -= std::min(defender->energy, 8LL + combo * 2);
        attacker->losses += 1;
        attacker->streak = 0;
        attacker->energy -= std::min(attacker->energy, damage / 3);
        winner = defender;
    }
    std::string suffix = winner == attacker ? knockout(defender) : knockout(attacker);
    return "OK FIGHT " + winner->id + " " + std::to_string(damage) + " " +
        std::to_string(attacker->energy) + " " + std::to_string(defender->energy) +
        suffix;
}
