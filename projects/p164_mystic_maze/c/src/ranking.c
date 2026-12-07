#include "app.h"

static bool hero_before(const Hero *a, const Hero *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    if (a->hp != b->hp) {
        return a->hp > b->hp;
    }
    return a->id < b->id;
}

int order_heroes(const GameState *state, const Hero *out[]) {
    int count = 0;
    for (int i = 0; i < state->hero_count; ++i) {
        out[count] = &state->heroes[i];
        count += 1;
    }
    for (int i = 1; i < count; ++i) {
        const Hero *key = out[i];
        int j = i - 1;
        while (j >= 0 && hero_before(key, out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    return count;
}

void cmd_rank(const GameState *state, const Command *cmd) {
    if (!arity_ok(cmd, 1)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int limit = 0;
    if (!parse_integer(arg_at(cmd, 0), &limit)) {
        printf("ERR INT\n");
        return;
    }
    if (limit < 1 || limit > MAX_HEROES) {
        printf("ERR RANGE\n");
        return;
    }
    const Hero *ordered[MAX_HEROES];
    int total = order_heroes(state, ordered);
    if (total == 0) {
        printf("RANK_EMPTY\n");
        return;
    }
    int shown = 0;
    for (int i = 0; i < total; ++i) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        const Hero *hero = ordered[i];
        printf("RANK %d %d score=%d hp=%d alive=%d\n",
               shown, hero->id, hero->score, hero->hp, hero->alive);
    }
}
