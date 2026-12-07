#include "app.h"

int rank_compare(const void *left, const void *right) {
    const Booking *a = (const Booking *)left;
    const Booking *b = (const Booking *)right;
    int value_a = booking_value(a);
    int value_b = booking_value(b);
    if (value_a != value_b) {
        return value_a > value_b ? -1 : 1;
    }
    if (a->draw != b->draw) {
        return a->draw > b->draw ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void ranked_copy(const Festival *state, Booking *rows, int *count) {
    *count = state->count;
    for (int i = 0; i < state->count; ++i) {
        rows[i] = state->bookings[i];
    }
    if (*count > 1) {
        qsort(rows, (size_t)(*count), sizeof(Booking), rank_compare);
    }
}

void top_lines(Festival *state, ll limit, Out *out) {
    if (!state->initialized) {
        out_add(out, "ERR E_STATE");
        return;
    }
    Booking rows[SLOT_COUNT];
    int count = 0;
    ranked_copy(state, rows, &count);
    ll show = limit;
    if (show > count) {
        show = count;
    }
    out_add(out, "TOP %lld", show);
    ll index = 0;
    ll rank = 1;
    while (index < show) {
        Booking *row = &rows[index];
        out_add(out, "rank=%lld id=%s value=%d draw=%lld slot=%lld",
                rank, row->id, booking_value(row), row->draw, row->slot);
        index += 1;
        rank += 1;
    }
}
