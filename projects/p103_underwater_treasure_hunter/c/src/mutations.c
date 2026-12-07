#include "app.h"

void init_command(State *state, int oxygen, int capacity) {
    init_state(state, oxygen, capacity);
    printf("OK INIT oxygen=%d capacity=%d\n", oxygen, capacity);
}

void dive_command(State *state, const char *site_id) {
    int site_index = find_site(site_id);
    if (site_index < 0) {
        printf("ERR SITE\n");
        return;
    }
    const Site *site = &SITES[site_index];
    int cost = site->depth / 10 + site->hazard;
    if (state->oxygen < cost) {
        printf("ERR OXYGEN\n");
        return;
    }
    push_history(state);
    state->oxygen -= cost;
    state->current = site_index;
    state->visits[site_index] += 1;
    state->dives += 1;
    state->ops += 1;
    printf("OK DIVE %s oxygen=%d\n", site->id, state->oxygen);
}

void scan_command(State *state) {
    if (state->current < 0) {
        printf("ERR NO_SITE\n");
        return;
    }
    const char *site_id = SITES[state->current].id;
    int target = -1;
    for (int index = 0; index < MAX_TREASURES; index += 1) {
        if (strcmp(TREASURES[index].site, site_id) == 0) {
            if (!state->revealed[index] && !state->collected[index]) {
                target = index;
                break;
            }
        }
    }
    if (target < 0) {
        printf("ERR EXHAUSTED\n");
        return;
    }
    int cost = 2 + SITES[state->current].hazard;
    if (state->oxygen < cost) {
        printf("ERR OXYGEN\n");
        return;
    }
    push_history(state);
    state->oxygen -= cost;
    state->revealed[target] = 1;
    state->scans += 1;
    state->ops += 1;
    printf("OK SCAN %s oxygen=%d\n", TREASURES[target].id, state->oxygen);
}

void collect_command(State *state, const char *treasure_id) {
    if (state->current < 0) {
        printf("ERR NO_SITE\n");
        return;
    }
    int index = find_treasure(treasure_id);
    if (index < 0) {
        printf("ERR ID\n");
        return;
    }
    const Treasure *item = &TREASURES[index];
    if (strcmp(item->site, SITES[state->current].id) != 0) {
        printf("ERR SITE\n");
        return;
    }
    if (state->collected[index]) {
        printf("ERR COLLECTED\n");
        return;
    }
    if (!state->revealed[index]) {
        printf("ERR HIDDEN\n");
        return;
    }
    int cost = (item->weight + 1) / 2;
    if (state->oxygen < cost) {
        printf("ERR OXYGEN\n");
        return;
    }
    int used = used_weight(state);
    if (used + item->weight > state->capacity) {
        printf("ERR CAPACITY\n");
        return;
    }
    push_history(state);
    state->oxygen -= cost;
    state->collected[index] = 1;
    state->score += item->value;
    state->ops += 1;
    printf("OK COLLECT %s value=%d oxygen=%d used=%d\n",
           item->id, item->value, state->oxygen, used_weight(state));
}
