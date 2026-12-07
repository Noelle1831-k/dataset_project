#include "app.h"

static int adj_at(const Store *store, int row, int col) {
    size_t stride = (size_t)store->cap;
    return store->adj[(size_t)row * stride + (size_t)col] != 0;
}

static void store_grow(Store *store, int need) {
    if (need <= store->cap) {
        return;
    }
    int new_cap = store->cap > 0 ? store->cap : 8;
    while (new_cap < need) {
        new_cap *= 2;
    }
    Note *slots = (Note *)calloc((size_t)new_cap, sizeof(Note));
    unsigned char *adj =
        (unsigned char *)calloc((size_t)new_cap * (size_t)new_cap, 1);
    if (slots == NULL || adj == NULL) {
        fprintf(stderr, "ERR MEMORY\n");
        exit(1);
    }
    for (int row = 0; row < store->len; row++) {
        slots[row] = store->slots[row];
    }
    for (int row = 0; row < store->len; row++) {
        for (int col = 0; col < store->len; col++) {
            if (adj_at(store, row, col)) {
                adj[(size_t)row * (size_t)new_cap + (size_t)col] = 1;
            }
        }
    }
    free(store->slots);
    free(store->adj);
    store->slots = slots;
    store->adj = adj;
    store->cap = new_cap;
}

void store_init(State *state) {
    memset(state, 0, sizeof(State));
    store_grow(&state->store, 8);
}

void store_free(State *state) {
    free(state->store.slots);
    free(state->store.adj);
    state->store.slots = NULL;
    state->store.adj = NULL;
}

int slot_of(State *state, const char *note_id) {
    Store *store = &state->store;
    for (int slot = 0; slot < store->len; slot++) {
        if (store->slots[slot].alive &&
            strcmp(store->slots[slot].id, note_id) == 0) {
            return slot;
        }
    }
    return -1;
}

Note *note_by_id(State *state, const char *note_id) {
    int slot = slot_of(state, note_id);
    if (slot < 0) {
        return NULL;
    }
    return &state->store.slots[slot];
}

int has_note(State *state, const char *note_id) {
    return slot_of(state, note_id) >= 0;
}

Note *note_at(State *state, int slot) {
    if (slot < 0 || slot >= state->store.len || !state->store.slots[slot].alive) {
        return NULL;
    }
    return &state->store.slots[slot];
}

int neighbors_at(State *state, int slot, int *out) {
    Store *store = &state->store;
    int count = 0;
    if (slot < 0 || slot >= store->len) {
        return 0;
    }
    for (int other = 0; other < store->len; other++) {
        if (adj_at(store, slot, other)) {
            out[count] = other;
            count += 1;
        }
    }
    return count;
}

Note *add_note_raw(State *state, const Note *note) {
    Store *store = &state->store;
    store_grow(store, store->len + 1);
    Note *slot = &store->slots[store->len];
    *slot = *note;
    slot->alive = true;
    store->len += 1;
    store->live += 1;
    return slot;
}

void remove_note_raw(State *state, const char *note_id) {
    Store *store = &state->store;
    int slot = slot_of(state, note_id);
    if (slot < 0) {
        return;
    }
    for (int other = 0; other < store->len; other++) {
        store->adj[(size_t)slot * (size_t)store->cap + (size_t)other] = 0;
        store->adj[(size_t)other * (size_t)store->cap + (size_t)slot] = 0;
    }
    store->slots[slot].alive = false;
    store->live -= 1;
}

void set_link_raw(State *state, const char *first, const char *second,
                  int mode) {
    Store *store = &state->store;
    int left = slot_of(state, first);
    int right = slot_of(state, second);
    if (left < 0 || right < 0 || left == right) {
        return;
    }
    unsigned char value = mode == 1 ? 1 : 0;
    store->adj[(size_t)left * (size_t)store->cap + (size_t)right] = value;
    store->adj[(size_t)right * (size_t)store->cap + (size_t)left] = value;
}

int are_linked(State *state, const char *first, const char *second) {
    int left = slot_of(state, first);
    int right = slot_of(state, second);
    if (left < 0 || right < 0) {
        return 0;
    }
    return adj_at(&state->store, left, right);
}

int degree_of(State *state, const char *note_id) {
    int slot = slot_of(state, note_id);
    if (slot < 0) {
        return 0;
    }
    int total = 0;
    Store *store = &state->store;
    for (int other = 0; other < store->len; other++) {
        if (adj_at(store, slot, other)) {
            total += 1;
        }
    }
    return total;
}

int note_count(State *state) {
    return state->store.live;
}

int edge_count(State *state) {
    int total = 0;
    Store *store = &state->store;
    for (int row = 0; row < store->len; row++) {
        for (int col = 0; col < store->len; col++) {
            if (adj_at(store, row, col)) {
                total += 1;
            }
        }
    }
    return total / 2;
}
