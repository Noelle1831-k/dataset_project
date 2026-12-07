#include "app.hpp"

const char *WEATHER_NAMES[5] = {"sunny", "clear", "rain", "storm", "heat"};
const ll WEATHER_BP[5] = {12000, 10800, 8500, 7000, 9500};

static ll clamp_int(ll value, ll low, ll high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

std::string book(Festival &state, History &hist, const std::string &ident,
                 const std::string &genre, const OptionalInt &fee,
                 const OptionalInt &draw, const OptionalInt &slot) {
    if (!state.initialized) {
        return "ERR E_STATE";
    }
    bool valid_fee = fee.ok && MIN_FEE <= fee.value && fee.value <= MAX_FEE;
    bool valid_draw = draw.ok && 1 <= draw.value && draw.value <= MAX_DRAW;
    bool valid_slot = slot.ok && 1 <= slot.value && slot.value <= SLOT_COUNT;
    if (!valid_fee || !valid_draw) {
        return "ERR E_ARGS";
    }
    if (!valid_slot) {
        return "ERR E_SLOT";
    }
    int existing = state.find(ident);
    if (existing < 0) {
        if (state.slot_owner(slot.value) >= 0) {
            return "ERR E_SLOT";
        }
        if (state.count() >= SLOT_COUNT) {
            return "ERR E_LIMIT";
        }
        if (state.budget < fee.value) {
            return "ERR E_BUDGET";
        }
        hist.record(state.snapshot());
        Booking entry;
        entry.id = ident;
        entry.genre = genre;
        entry.fee = fee.value;
        entry.draw = draw.value;
        entry.slot = slot.value;
        state.bookings.push_back(entry);
        state.budget -= fee.value;
        state.spent += fee.value;
        return "OK book " + ident + " slot=" + std::to_string(slot.value)
               + " fee=" + std::to_string(fee.value);
    }
    int other = state.slot_owner(slot.value);
    if (other >= 0 && other != existing) {
        return "ERR E_SLOT";
    }
    ll net = fee.value - state.bookings[existing].fee;
    if (state.budget - net < 0) {
        return "ERR E_BUDGET";
    }
    hist.record(state.snapshot());
    state.budget -= net;
    state.spent += net;
    Booking &entry = state.bookings[existing];
    entry.genre = genre;
    entry.fee = fee.value;
    entry.draw = draw.value;
    entry.slot = slot.value;
    return "OK update " + ident + " slot=" + std::to_string(slot.value)
           + " fee=" + std::to_string(fee.value);
}

std::string cancel(Festival &state, History &hist, const std::string &ident) {
    if (!state.initialized) {
        return "ERR E_STATE";
    }
    int target = state.find(ident);
    if (target < 0) {
        return "ERR E_NOID";
    }
    ll refund = (state.bookings[target].fee * 90) / 100;
    hist.record(state.snapshot());
    state.bookings.erase(state.bookings.begin() + target);
    state.budget += refund;
    state.spent -= refund;
    return "OK cancel " + ident + " refund=" + std::to_string(refund);
}

std::string set_price(Festival &state, History &hist, const OptionalInt &cents) {
    if (!state.initialized) {
        return "ERR E_STATE";
    }
    if (!cents.ok || cents.value < 0 || cents.value > MAX_PRICE) {
        return "ERR E_PRICE";
    }
    hist.record(state.snapshot());
    state.price_cents = cents.value;
    return "OK price " + std::to_string(cents.value);
}

ll demand_bp(ll price) {
    if (price <= 6000) {
        ll value = 10000 + ((6000 - price) / 6);
        return std::min<ll>(13000, value);
    }
    ll value = 10000 - ((price - 6000) / 3);
    return std::max<ll>(2500, value);
}

DayMetrics simulate_day(Festival &state) {
    DayMetrics result;
    ll day = state.day + 1;
    int weather = static_cast<int>(day % 5);
    ll weather_bp = WEATHER_BP[weather];
    ll comp_bp = (day % 7 == 3) ? 6000 : 10000;
    ll rep_bp = 7000 + state.reputation * 60;
    ll raw = (state.draw_sum() * weather_bp) / 10000;
    ll attendance = (raw * demand_bp(state.price_cents)) / 10000;
    attendance = (attendance * rep_bp) / 10000;
    attendance = (attendance * comp_bp) / 10000;
    if (attendance > CAPACITY) {
        attendance = CAPACITY;
    }
    ll revenue = attendance * state.price_cents;
    ll delta = 0;
    ll crowd = (attendance * 10000) / CAPACITY;
    if (crowd >= 8500) {
        delta += 3;
    } else if (crowd >= 5000) {
        delta += 1;
    } else if (crowd < 1500) {
        delta -= 2;
    }
    if (state.price_cents > 12000) {
        delta -= 2;
    } else if (state.price_cents < 2000) {
        delta += 1;
    }
    if (weather == 3) {
        delta -= 1;
    }
    if (state.count() == 0) {
        delta -= 2;
    }
    state.day = day;
    state.tickets += attendance;
    state.revenue_cents += revenue;
    state.budget += revenue / 100;
    state.reputation = clamp_int(state.reputation + delta, 0, 100);
    result.day = day;
    result.weather = weather;
    result.tickets = attendance;
    result.revenue = revenue;
    result.delta = delta;
    return result;
}

std::vector<std::string> step(Festival &state, History &hist, const OptionalInt &days) {
    std::vector<std::string> lines;
    if (!state.initialized) {
        lines.push_back("ERR E_STATE");
        return lines;
    }
    if (!days.ok || days.value < 1 || days.value > 30) {
        lines.push_back("ERR E_DAYS");
        return lines;
    }
    hist.record(state.snapshot());
    ll total_tickets = 0;
    ll total_revenue = 0;
    for (ll i = 0; i < days.value; ++i) {
        DayMetrics metrics = simulate_day(state);
        total_tickets += metrics.tickets;
        total_revenue += metrics.revenue;
        lines.push_back(format_day(metrics));
    }
    lines.push_back("STEP days=" + std::to_string(days.value)
                    + " tickets=" + std::to_string(total_tickets)
                    + " revenue_cents=" + std::to_string(total_revenue)
                    + " rep=" + std::to_string(state.reputation)
                    + " day=" + std::to_string(state.day));
    return lines;
}
