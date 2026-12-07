#include "app.h"

const char *WEATHER_NAMES[5] = {"sunny", "clear", "rain", "storm", "heat"};
const ll WEATHER_BP[5] = {12000, 10800, 8500, 7000, 9500};

static char mutation_line[MAX_LINE_TEXT];

const char *book_artist(Festival *state, History *hist, const char *ident,
                        const char *genre, OptInt fee, OptInt draw, OptInt slot) {
    if (!state->initialized) {
        return "ERR E_STATE";
    }
    bool valid_fee = fee.ok && fee.value >= MIN_FEE && fee.value <= MAX_FEE;
    bool valid_draw = draw.ok && draw.value >= 1 && draw.value <= MAX_DRAW;
    bool valid_slot = slot.ok && slot.value >= 1 && slot.value <= SLOT_COUNT;
    if (!valid_fee || !valid_draw) {
        return "ERR E_ARGS";
    }
    if (!valid_slot) {
        return "ERR E_SLOT";
    }
    int existing = festival_find(state, ident);
    if (existing < 0) {
        if (festival_slot_owner(state, slot.value) >= 0) {
            return "ERR E_SLOT";
        }
        if (state->count >= SLOT_COUNT) {
            return "ERR E_LIMIT";
        }
        if (state->budget < fee.value) {
            return "ERR E_BUDGET";
        }
        Snapshot snap;
        take_snapshot(state, &snap);
        history_record(hist, &snap);
        Booking *row = &state->bookings[state->count];
        snprintf(row->id, sizeof(row->id), "%s", ident);
        snprintf(row->genre, sizeof(row->genre), "%s", genre);
        row->fee = fee.value;
        row->draw = draw.value;
        row->slot = slot.value;
        state->count += 1;
        state->budget -= fee.value;
        state->spent += fee.value;
        snprintf(mutation_line, MAX_LINE_TEXT, "OK book %s slot=%lld fee=%lld",
                 ident, slot.value, fee.value);
        return mutation_line;
    }
    int other = festival_slot_owner(state, slot.value);
    if (other >= 0 && strcmp(state->bookings[other].id, ident) != 0) {
        return "ERR E_SLOT";
    }
    ll net = fee.value - state->bookings[existing].fee;
    if (state->budget - net < 0) {
        return "ERR E_BUDGET";
    }
    Snapshot snap;
    take_snapshot(state, &snap);
    history_record(hist, &snap);
    state->budget -= net;
    state->spent += net;
    Booking *row = &state->bookings[existing];
    snprintf(row->genre, sizeof(row->genre), "%s", genre);
    row->fee = fee.value;
    row->draw = draw.value;
    row->slot = slot.value;
    snprintf(mutation_line, MAX_LINE_TEXT, "OK update %s slot=%lld fee=%lld",
             ident, slot.value, fee.value);
    return mutation_line;
}

const char *cancel_artist(Festival *state, History *hist, const char *ident) {
    if (!state->initialized) {
        return "ERR E_STATE";
    }
    int target = festival_find(state, ident);
    if (target < 0) {
        return "ERR E_NOID";
    }
    ll refund = (state->bookings[target].fee * 90) / 100;
    Snapshot snap;
    take_snapshot(state, &snap);
    history_record(hist, &snap);
    for (int i = target; i < state->count - 1; ++i) {
        state->bookings[i] = state->bookings[i + 1];
    }
    state->count -= 1;
    state->budget += refund;
    state->spent -= refund;
    snprintf(mutation_line, MAX_LINE_TEXT, "OK cancel %s refund=%lld", ident, refund);
    return mutation_line;
}

const char *set_price(Festival *state, History *hist, OptInt cents) {
    if (!state->initialized) {
        return "ERR E_STATE";
    }
    if (!cents.ok || cents.value < 0 || cents.value > MAX_PRICE) {
        return "ERR E_PRICE";
    }
    Snapshot snap;
    take_snapshot(state, &snap);
    history_record(hist, &snap);
    state->price_cents = cents.value;
    snprintf(mutation_line, MAX_LINE_TEXT, "OK price %lld", cents.value);
    return mutation_line;
}

ll demand_bp(ll price) {
    if (price <= 6000) {
        ll value = 10000 + ((6000 - price) / 6);
        if (value > 13000) {
            value = 13000;
        }
        return value;
    }
    ll value = 10000 - ((price - 6000) / 3);
    if (value < 2500) {
        value = 2500;
    }
    return value;
}

DayMetrics simulate_day(Festival *state) {
    DayMetrics metrics;
    ll day = state->day + 1;
    int weather = (int)(day % 5);
    ll weather_bp = WEATHER_BP[weather];
    ll comp_bp = (day % 7 == 3) ? 6000 : 10000;
    ll rep_bp = 7000 + state->reputation * 60;
    ll draw_total = 0;
    for (int i = 0; i < state->count; ++i) {
        draw_total += state->bookings[i].draw;
    }
    ll raw = (draw_total * weather_bp) / 10000;
    ll attendance = (raw * demand_bp(state->price_cents)) / 10000;
    attendance = (attendance * rep_bp) / 10000;
    attendance = (attendance * comp_bp) / 10000;
    if (attendance > CAPACITY) {
        attendance = CAPACITY;
    }
    ll revenue = attendance * state->price_cents;
    ll delta = 0;
    ll crowd = (attendance * 10000) / CAPACITY;
    if (crowd >= 8500) {
        delta += 3;
    } else if (crowd >= 5000) {
        delta += 1;
    } else if (crowd < 1500) {
        delta -= 2;
    }
    if (state->price_cents > 12000) {
        delta -= 2;
    } else if (state->price_cents < 2000) {
        delta += 1;
    }
    if (weather == 3) {
        delta -= 1;
    }
    if (state->count == 0) {
        delta -= 2;
    }
    state->day = day;
    state->tickets += attendance;
    state->revenue_cents += revenue;
    state->budget += revenue / 100;
    ll rep = state->reputation + delta;
    if (rep < 0) {
        rep = 0;
    }
    if (rep > 100) {
        rep = 100;
    }
    state->reputation = rep;
    metrics.weather = weather;
    metrics.tickets = attendance;
    metrics.revenue = revenue;
    metrics.delta = delta;
    return metrics;
}

void step_days(Festival *state, History *hist, OptInt days, Out *out) {
    if (!state->initialized) {
        out_add(out, "ERR E_STATE");
        return;
    }
    if (!days.ok || days.value < 1 || days.value > 30) {
        out_add(out, "ERR E_DAYS");
        return;
    }
    Snapshot snap;
    take_snapshot(state, &snap);
    history_record(hist, &snap);
    ll total_tickets = 0;
    ll total_revenue = 0;
    for (ll i = 0; i < days.value; ++i) {
        DayMetrics metrics = simulate_day(state);
        total_tickets += metrics.tickets;
        total_revenue += metrics.revenue;
        char line[MAX_LINE_TEXT];
        format_day(&metrics, state->day, line, MAX_LINE_TEXT);
        out_add(out, "%s", line);
    }
    out_add(out, "STEP days=%lld tickets=%lld revenue_cents=%lld rep=%lld day=%lld",
            days.value, total_tickets, total_revenue, state->reputation, state->day);
}
