#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::clamp_rating(i64 value) {
    if (value < 0) {
        return 0;
    }
    if (value > 10000) {
        return 10000;
    }
    return value;
}

int engine::room_capacity(const string &kind) {
    if (kind == "standard") {
        return 2;
    }
    if (kind == "deluxe") {
        return 3;
    }
    if (kind == "suite") {
        return 4;
    }
    throw invalid_argument("room type");
}

unordered_map<string, int> engine::room_inventory(int rooms) {
    int standard = rooms / 2;
    int deluxe = rooms / 3;
    return {{"standard", standard}, {"deluxe", deluxe},
            {"suite", rooms - standard - deluxe}};
}

Booking engine::domain_build(const string &id, const string &kind,
                             int nights, int guests, i64 rate) {
    int capacity = room_capacity(kind);
    if (guests < 1 || guests > capacity) {
        throw invalid_argument("guests");
    }
    if (nights < 1 || nights > 30) {
        throw invalid_argument("nights");
    }
    if (rate < 1 || rate > 1000000) {
        throw invalid_argument("rate");
    }
    Booking booking;
    booking.id = id;
    booking.kind = kind;
    booking.nights = nights;
    booking.remaining = nights;
    booking.guests = guests;
    booking.rate = rate;
    booking.status = Status::Active;
    return booking;
}
