#include "app.h"

void state_init(GameState *state) {
    state->ready = false;
    state->day = 0;
    state->cash = 0;
    state->capacity = 0;
    state->reputation = 0;
    state->units_sold = 0;
    state->revenue = 0;
    state->cogs = 0;
    state->wages = 0;
    state->lost = 0;
    state->stockouts = 0;
    state->sku_count = 0;
    state->staff_len = 0;
}

void state_reset(GameState *state, long long cash, long long capacity) {
    state->ready = true;
    state->day = 0;
    state->cash = cash;
    state->capacity = capacity;
    state->reputation = 50;
    state->units_sold = 0;
    state->revenue = 0;
    state->cogs = 0;
    state->wages = 0;
    state->lost = 0;
    state->stockouts = 0;
    state->sku_count = 0;
    state->staff_len = 0;
}

Sku *find_sku(GameState *state, const char *sku_id) {
    for (int i = 0; i < state->sku_count; ++i) {
        if (strcmp(state->skus[i].id, sku_id) == 0) {
            return &state->skus[i];
        }
    }
    return NULL;
}

Sku *create_sku(GameState *state, const char *sku_id) {
    if (state->sku_count >= MAX_SKUS) {
        return NULL;
    }
    Sku *sku = &state->skus[state->sku_count];
    state->sku_count += 1;
    strncpy(sku->id, sku_id, 16);
    sku->id[16] = '\0';
    sku->qty = 0;
    sku->cost = 0;
    sku->price = 0;
    sku->sold = 0;
    sku->revenue = 0;
    sku->cogs = 0;
    sku->stockouts = 0;
    return sku;
}

long long used_capacity(const GameState *state) {
    long long total = 0;
    for (int i = 0; i < state->sku_count; ++i) {
        total += state->skus[i].qty;
    }
    return total;
}

int staff_count(const GameState *state) {
    return state->staff_len;
}

long long total_wages(const GameState *state) {
    long long total = 0;
    for (int i = 0; i < state->staff_len; ++i) {
        total += state->staff[i].wage;
    }
    return total;
}

void snapshot_state(const GameState *state, Snapshot *out) {
    out->ready = state->ready;
    out->day = state->day;
    out->cash = state->cash;
    out->capacity = state->capacity;
    out->reputation = state->reputation;
    out->units_sold = state->units_sold;
    out->revenue = state->revenue;
    out->cogs = state->cogs;
    out->wages = state->wages;
    out->lost = state->lost;
    out->stockouts = state->stockouts;
    out->sku_count = state->sku_count;
    out->staff_len = state->staff_len;
    for (int i = 0; i < state->sku_count; ++i) {
        out->skus[i] = state->skus[i];
    }
    for (int i = 0; i < state->staff_len; ++i) {
        out->staff[i] = state->staff[i];
    }
}

void restore_state(GameState *state, const Snapshot *snap) {
    state->ready = snap->ready;
    state->day = snap->day;
    state->cash = snap->cash;
    state->capacity = snap->capacity;
    state->reputation = snap->reputation;
    state->units_sold = snap->units_sold;
    state->revenue = snap->revenue;
    state->cogs = snap->cogs;
    state->wages = snap->wages;
    state->lost = snap->lost;
    state->stockouts = snap->stockouts;
    state->sku_count = snap->sku_count;
    state->staff_len = snap->staff_len;
    for (int i = 0; i < snap->sku_count; ++i) {
        state->skus[i] = snap->skus[i];
    }
    for (int i = 0; i < snap->staff_len; ++i) {
        state->staff[i] = snap->staff[i];
    }
}
