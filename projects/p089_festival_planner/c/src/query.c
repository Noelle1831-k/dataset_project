#include "app.h"

static int compare_slot(const void *left, const void *right) {
    const Booking *a = (const Booking *)left;
    const Booking *b = (const Booking *)right;
    if (a->slot < b->slot) {
        return -1;
    }
    if (a->slot > b->slot) {
        return 1;
    }
    return 0;
}

void list_lines(Festival *state, const char *genre, Out *out) {
    if (!state->initialized) {
        out_add(out, "ERR E_STATE");
        return;
    }
    Booking rows[SLOT_COUNT];
    int count = 0;
    for (int i = 0; i < state->count; ++i) {
        if (genre == NULL || strcmp(state->bookings[i].genre, genre) == 0) {
            rows[count] = state->bookings[i];
            count += 1;
        }
    }
    if (count > 1) {
        qsort(rows, (size_t)count, sizeof(Booking), compare_slot);
    }
    out_add(out, "LIST %d", count);
    for (int i = 0; i < count; ++i) {
        out_add(out, "slot=%lld id=%s genre=%s fee=%lld draw=%lld value=%d",
                rows[i].slot, rows[i].id, rows[i].genre, rows[i].fee,
                rows[i].draw, booking_value(&rows[i]));
    }
}

void state_line(Festival *state, char *line, int cap) {
    if (!state->initialized) {
        snprintf(line, (size_t)cap, "STATE initialized=0");
        return;
    }
    snprintf(line, (size_t)cap,
             "STATE initialized=1 day=%lld budget=%lld price=%lld rep=%lld "
             "bookings=%d tickets=%lld revenue_cents=%lld spent=%lld slots=%d",
             state->day, state->budget, state->price_cents, state->reputation,
             state->count, state->tickets, state->revenue_cents, state->spent,
             SLOT_COUNT);
}

int free_slot_count(Festival *state) {
    int free_count = 0;
    for (int slot = 1; slot <= SLOT_COUNT; ++slot) {
        bool used = false;
        for (int i = 0; i < state->count; ++i) {
            if (state->bookings[i].slot == slot) {
                used = true;
                break;
            }
        }
        if (!used) {
            free_count += 1;
        }
    }
    return free_count;
}
