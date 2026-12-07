#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine() {
    state.rating = 7000;
}

string OperationEngine::initialize(const LexLine &line) {
    i64 cash;
    i64 rooms;
    i64 staff;
    try {
        vector<string> values = lex_fields(line, {"cash", "rooms", "staff"});
        cash = lex_int(values[0], 0, 1000000000, "cash");
        rooms = lex_int(values[1], 1, 500, "rooms");
        staff = lex_int(values[2], 1, 200, "staff");
    } catch (...) {
        return "ERR BAD_ARG";
    }
    state = HotelState{};
    state.initialized = true;
    state.cash = cash;
    state.rooms = static_cast<int>(rooms);
    state.staff = static_cast<int>(staff);
    state.rating = 7000;
    journal.clear();
    return "OK hotel=open cash=" + to_string(cash) + " rooms="
        + to_string(rooms) + " staff=" + to_string(staff);
}

string OperationEngine::book(const LexLine &line) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    string id;
    string kind;
    int nights;
    int guests;
    i64 rate;
    try {
        vector<string> values = lex_fields(
            line, {"id", "type", "nights", "guests", "rate"});
        id = lex_id(values[0]);
        kind = values[1];
        nights = static_cast<int>(lex_int(values[2], 1, 30, "nights"));
        guests = static_cast<int>(lex_int(values[3], 1, 4, "guests"));
        rate = lex_int(values[4], 1, 1000000, "rate");
        if (kind != "standard" && kind != "deluxe" && kind != "suite") {
            return "ERR BAD_ARG";
        }
    } catch (...) {
        return "ERR BAD_ARG";
    }
    if (state.registry.contains(id)) {
        return "ERR DUPLICATE";
    }
    if (guests > room_capacity(kind)) {
        return "ERR BAD_ARG";
    }
    if (state.registry.used_rooms(kind) >= room_inventory(state.rooms)[kind]) {
        return "ERR FULL";
    }
    Booking booking = domain_build(id, kind, nights, guests, rate);
    journal.capture(state);
    state.registry.append(booking);
    return "OK booking=" + id + " type=" + kind + " nights="
        + to_string(nights) + " guests=" + to_string(guests) + " rate="
        + to_string(rate);
}

string OperationEngine::modify(const LexLine &line) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    string id;
    int nights;
    int guests;
    i64 rate;
    try {
        vector<string> values = lex_fields(
            line, {"id", "nights", "guests", "rate"});
        id = lex_id(values[0]);
        nights = static_cast<int>(lex_int(values[1], 1, 30, "nights"));
        guests = static_cast<int>(lex_int(values[2], 1, 4, "guests"));
        rate = lex_int(values[3], 1, 1000000, "rate");
    } catch (...) {
        return "ERR BAD_ARG";
    }
    Booking *record = state.registry.find(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (record->status != Status::Active) {
        return "ERR BAD_ARG";
    }
    int consumed = record->nights - record->remaining;
    int next_remaining = nights - consumed;
    if (next_remaining <= 0 || guests > room_capacity(record->kind)) {
        return "ERR BAD_ARG";
    }
    journal.capture(state);
    record->nights = nights;
    record->remaining = next_remaining;
    record->guests = guests;
    record->rate = rate;
    return "OK booking=" + id + " nights=" + to_string(nights) + " guests="
        + to_string(guests) + " rate=" + to_string(rate);
}

string OperationEngine::cancel(const LexLine &line) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    string id;
    try {
        vector<string> values = lex_fields(line, {"id"});
        id = lex_id(values[0]);
    } catch (...) {
        return "ERR BAD_ARG";
    }
    Booking *record = state.registry.find(id);
    if (record == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (record->status != Status::Active) {
        return "ERR BAD_ARG";
    }
    i64 fee = record->rate * record->remaining / 4;
    journal.capture(state);
    record->status = Status::Cancelled;
    ++state.cancelled;
    state.cash += fee;
    state.revenue += fee;
    state.rating = clamp_rating(state.rating - 200);
    return "OK booking=" + id + " fee=" + to_string(fee);
}

string OperationEngine::advance(const LexLine &line) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    int days;
    try {
        vector<string> values = lex_fields(line, {"days"});
        days = static_cast<int>(lex_int(values[0], 1, 30, "days"));
    } catch (...) {
        return "ERR BAD_ARG";
    }
    journal.capture(state);
    i64 earned = 0;
    int finished = 0;
    i64 service_limit = static_cast<i64>(state.staff) * 8;
    for (int day_index = 0; day_index < days; ++day_index) {
        for (Booking &record : state.registry.records) {
            if (record.status != Status::Active) {
                continue;
            }
            earned += record.rate;
            state.cash += record.rate;
            state.revenue += record.rate;
            --record.remaining;
            if (record.remaining == 0) {
                record.status = Status::Completed;
                ++state.completed;
                ++finished;
            }
        }
        i64 load = 0;
        for (Booking *record : state.registry.active()) {
            load += record->guests;
        }
        if (load > 0 && load <= service_limit) {
            state.rating = clamp_rating(state.rating + 20);
        } else if (load > service_limit) {
            i64 raw_penalty = (load - service_limit) * 100 / service_limit;
            i64 penalty = min<i64>(500, raw_penalty);
            state.rating = clamp_rating(state.rating - penalty);
        }
        ++state.day;
    }
    return "OK day=" + to_string(state.day) + " revenue=" + to_string(earned)
        + " completed=" + to_string(finished) + " rating="
        + to_string(state.rating);
}

string OperationEngine::rollback(const LexLine &line) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    int steps;
    try {
        vector<string> values = lex_fields(line, {"steps"});
        steps = static_cast<int>(lex_int(values[0], 1, 64, "steps"));
    } catch (...) {
        return "ERR BAD_ARG";
    }
    HotelState restored;
    if (!journal.rollback(steps, restored)) {
        return "ERR EMPTY";
    }
    state = restored;
    return "OK day=" + to_string(state.day) + " active="
        + to_string(state.registry.active().size()) + " journal="
        + to_string(journal.size());
}
