#include "app.h"

static int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

void cmd_add(Store *store, History *history, char **tokens, int count,
             char *output, size_t capacity) {
    if (count != 5) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    if (!valid_token(tokens[1]) || !valid_token(tokens[2])) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    ParseResult power = parse_bounded(tokens[3], 0, 9999);
    if (!result_ok(power)) {
        appendf(output, capacity, "ERR %s", power.code);
        return;
    }
    ParseResult energy = parse_bounded(tokens[4], 0, 999);
    if (!result_ok(energy)) {
        appendf(output, capacity, "ERR %s", energy.code);
        return;
    }
    if (store_get(store, tokens[1]) != NULL) {
        appendf(output, capacity, "ERR DUP");
        return;
    }
    if (store_count(store) >= MAX_HEROES) {
        appendf(output, capacity, "ERR FULL");
        return;
    }
    history_record(history, store);
    Hero hero = make_hero(tokens[1], tokens[2], power.value, energy.value);
    store_add(store, &hero);
    appendf(output, capacity, "OK ADD %s", tokens[1]);
}

void cmd_train(Store *store, History *history, char **tokens, int count,
               char *output, size_t capacity) {
    if (count < 2 || !valid_token(tokens[1])) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    Hero *hero = store_get(store, tokens[1]);
    if (hero == NULL) {
        appendf(output, capacity, "ERR NO_HERO");
        return;
    }
    if (!hero->active) {
        appendf(output, capacity, "ERR INACTIVE");
        return;
    }
    if (count != 4) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    ParseResult dp = parse_bounded(tokens[2], -999, 999);
    if (!result_ok(dp)) {
        appendf(output, capacity, "ERR %s", dp.code);
        return;
    }
    ParseResult de = parse_bounded(tokens[3], -999, 999);
    if (!result_ok(de)) {
        appendf(output, capacity, "ERR %s", de.code);
        return;
    }
    long long power = hero->power + dp.value;
    long long energy = hero->energy + de.value;
    if (!in_range(power, 0, 9999) || !in_range(energy, 0, 999)) {
        appendf(output, capacity, "ERR RANGE");
        return;
    }
    history_record(history, store);
    hero->power = power;
    hero->energy = energy;
    appendf(output, capacity, "OK TRAIN %s %lld %lld",
            hero->id, hero->power, hero->energy);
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

void cmd_fight(Store *store, History *history, char **tokens, int count,
               char *output, size_t capacity) {
    if (count != 3) {
        appendf(output, capacity, "ERR ARG");
        return;
    }
    Hero *attacker = valid_token(tokens[1]) ? store_get(store, tokens[1]) : NULL;
    Hero *defender = valid_token(tokens[2]) ? store_get(store, tokens[2]) : NULL;
    if (attacker == NULL || defender == NULL) {
        appendf(output, capacity, "ERR NO_HERO");
        return;
    }
    if (strcmp(attacker->id, defender->id) == 0) {
        appendf(output, capacity, "ERR SAME_HERO");
        return;
    }
    if (!attacker->active || !defender->active) {
        appendf(output, capacity, "ERR INACTIVE");
        return;
    }
    if (attacker->energy <= 0 || defender->energy <= 0) {
        appendf(output, capacity, "ERR EXHAUSTED");
        return;
    }
    int combo = combo_count(attacker->energy);
    long long strike = attacker->power * 10 + attacker->energy * 3 +
        (long long)combo * 40 + attacker->streak * 30;
    long long guard = defender->power * 8 + defender->energy * 2 + 120;
    history_record(history, store);
    long long damage = 0;
    Hero *winner = NULL;
    if (strike > guard) {
        long long margin = strike - guard;
        damage = margin / 10 + (long long)combo * 5 + 1;
        attacker->wins += 1;
        attacker->streak += 1;
        attacker->score += damage + attacker->streak * 2;
        attacker->energy -= attacker->energy < 10 + combo * 2
            ? attacker->energy : 10 + combo * 2;
        defender->losses += 1;
        defender->streak = 0;
        defender->energy -= defender->energy < damage / 2
            ? defender->energy : damage / 2;
        winner = attacker;
    } else {
        long long margin = guard - strike;
        damage = margin / 10 + (long long)combo * 3 + 1;
        defender->wins += 1;
        defender->streak += 1;
        defender->score += damage + defender->streak * 2;
        defender->energy -= defender->energy < 8 + combo * 2
            ? defender->energy : 8 + combo * 2;
        attacker->losses += 1;
        attacker->streak = 0;
        attacker->energy -= attacker->energy < damage / 3
            ? attacker->energy : damage / 3;
        winner = defender;
    }
    Hero *loser = winner == attacker ? defender : attacker;
    appendf(output, capacity, "OK FIGHT %s %lld %lld %lld",
            winner->id, damage, attacker->energy, defender->energy);
    if (loser->losses >= 3 && loser->active) {
        loser->active = 0;
        appendf(output, capacity, " KO %s", loser->id);
    }
}
