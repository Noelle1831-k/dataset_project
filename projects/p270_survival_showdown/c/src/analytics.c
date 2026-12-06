#include "app.h"

int total_hp(const Enemy *items, int count) {
    int total = 0;
    int index = 0;
    while (index < count) {
        total += items[index].hp;
        index += 1;
    }
    return total;
}

int mean_hp(const Enemy *items, int count) {
    if (count == 0) {
        return 0;
    }
    return total_hp(items, count) / count;
}

int median_hp(const Enemy *items, int count) {
    if (count == 0) {
        return 0;
    }
    int values[MAX_ENEMIES];
    int index = 0;
    while (index < count) {
        values[index] = items[index].hp;
        index += 1;
    }
    int pos = 1;
    while (pos < count) {
        int current = values[pos];
        int hole = pos;
        while (hole > 0 && values[hole - 1] > current) {
            values[hole] = values[hole - 1];
            hole -= 1;
        }
        values[hole] = current;
        pos += 1;
    }
    return values[(count - 1) / 2];
}

void cmd_stats(GameState *state, char *args[], int argc) {
    int total_bounty = 0;
    char top[64];
    int index = 0;
    (void)args;
    guard_init(state);
    if (!state->initialized) {
        return;
    }
    if (argc != 0) {
        set_error("ARGS");
        return;
    }
    while (index < state->count) {
        total_bounty += state->enemies[index].bounty;
        index += 1;
    }
    top_ids(state->enemies, state->count, 3, top, sizeof(top));
    printf("STATS tick=%d arena=%d enemies=%d alive=%d hp=%d ammo=%d score=%d kills=%d "
           "best_combo=%d total_hp=%d total_bounty=%d mean_hp=%d median_hp=%d top_bounty=%d "
           "top=%s\n",
           state->tick, state->arena, state->count, state->alive, state->hp, state->ammo,
           state->score, state->kills, state->best_combo, total_hp(state->enemies, state->count),
           total_bounty, mean_hp(state->enemies, state->count),
           median_hp(state->enemies, state->count), top_bounty(state->enemies, state->count), top);
}
