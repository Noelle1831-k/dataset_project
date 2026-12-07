#include "app.h"

int ship_score(const Ship *ship) {
    return ship->kills * 1000 + ship->attack * 10 + ship->hull;
}

static int compare_ranks(const void *left, const void *right) {
    const RankItem *a = (const RankItem *)left;
    const RankItem *b = (const RankItem *)right;
    if (a->kills != b->kills) {
        return a->kills > b->kills ? -1 : 1;
    }
    if (a->attack != b->attack) {
        return a->attack > b->attack ? -1 : 1;
    }
    if (a->hull != b->hull) {
        return a->hull > b->hull ? -1 : 1;
    }
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

int ranking_build(const GameState *state, RankItem *entries, int capacity) {
    int count = 0;
    int index = 0;
    while (index < state->ship_count && count < capacity) {
        const Ship *ship = &state->ships[index];
        if (ship->alive == 1) {
            entries[count].id = ship->id;
            entries[count].planet = ship->planet;
            entries[count].kills = ship->kills;
            entries[count].attack = ship->attack;
            entries[count].hull = ship->hull;
            entries[count].score = ship_score(ship);
            count += 1;
        }
        index += 1;
    }
    qsort(entries, (size_t)count, sizeof(RankItem), compare_ranks);
    return count;
}
