#include "app.h"

void state_init(State *state) {
    memset(state, 0, sizeof(State));
}

Sku *find_sku(State *state, const char *name) {
    int i;
    for (i = 0; i < state->sku_count; ++i) {
        if (strcmp(state->skus[i].name, name) == 0) {
            return &state->skus[i];
        }
    }
    return NULL;
}

Sku *ensure_sku(State *state, const char *name) {
    Sku *existing = find_sku(state, name);
    Sku *sku = NULL;
    if (existing != NULL) {
        return existing;
    }
    if (state->sku_count >= MAX_SKUS) {
        return NULL;
    }
    sku = &state->skus[state->sku_count];
    memset(sku, 0, sizeof(Sku));
    snprintf(sku->name, SKU_LEN, "%s", name);
    state->sku_count += 1;
    return sku;
}

long long total_onhand(const State *state) {
    long long units = 0;
    int i;
    for (i = 0; i < state->sku_count; ++i) {
        units += state->skus[i].on_hand;
    }
    return units;
}

int sku_count(const State *state) {
    return state->sku_count;
}

void accrue_holding(State *state) {
    state->holding += total_onhand(state);
}
