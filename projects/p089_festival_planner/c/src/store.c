#include "app.h"

void festival_reset(Festival *state, ll budget) {
    state->initialized = 1;
    state->budget = budget;
    state->price_cents = 6000;
    state->reputation = 50;
    state->day = 0;
    state->tickets = 0;
    state->revenue_cents = 0;
    state->spent = 0;
    state->count = 0;
}

int festival_find(const Festival *state, const char *ident) {
    for (int i = 0; i < state->count; ++i) {
        if (strcmp(state->bookings[i].id, ident) == 0) {
            return i;
        }
    }
    return -1;
}

int festival_slot_owner(const Festival *state, ll slot) {
    for (int i = 0; i < state->count; ++i) {
        if (state->bookings[i].slot == slot) {
            return i;
        }
    }
    return -1;
}

int booking_value(const Booking *booking) {
    ll raw = booking->draw * 1000;
    return (int)(raw / booking->fee);
}

void take_snapshot(const Festival *state, Snapshot *snap) {
    snap->day = state->day;
    snap->budget = state->budget;
    snap->price_cents = state->price_cents;
    snap->reputation = state->reputation;
    snap->tickets = state->tickets;
    snap->revenue_cents = state->revenue_cents;
    snap->spent = state->spent;
    snap->count = state->count;
    for (int i = 0; i < state->count; ++i) {
        snap->bookings[i] = state->bookings[i];
    }
}

void restore_snapshot(Festival *state, const Snapshot *snap) {
    state->day = snap->day;
    state->budget = snap->budget;
    state->price_cents = snap->price_cents;
    state->reputation = snap->reputation;
    state->tickets = snap->tickets;
    state->revenue_cents = snap->revenue_cents;
    state->spent = snap->spent;
    state->count = snap->count;
    for (int i = 0; i < snap->count; ++i) {
        state->bookings[i] = snap->bookings[i];
    }
}
