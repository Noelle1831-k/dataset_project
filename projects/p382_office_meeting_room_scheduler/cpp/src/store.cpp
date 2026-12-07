#include "app.hpp"

long long Booking::duration() const {
    return end - start;
}

bool Booking::overlaps(long long other_start, long long other_end) const {
    return start < other_end && other_start < end;
}

Room *Store::room(long long room_id) {
    auto found = rooms.find(room_id);
    if (found == rooms.end()) {
        return nullptr;
    }
    return &found->second;
}

Booking *Store::booking(long long booking_id) {
    auto found = bookings.find(booking_id);
    if (found == bookings.end()) {
        return nullptr;
    }
    return &found->second;
}

void Store::put_room(const Room &room) {
    rooms[room.room_id] = room;
}

void Store::put_booking(const Booking &booking) {
    bookings[booking.booking_id] = booking;
}

bool Store::remove_booking(long long booking_id) {
    return bookings.erase(booking_id) > 0;
}

std::vector<Booking> Store::room_bookings(long long room_id) const {
    std::vector<Booking> result;
    for (const auto &entry : bookings) {
        if (entry.second.room_id == room_id) {
            result.push_back(entry.second);
        }
    }
    return result;
}

std::vector<Booking> Store::active_bookings() const {
    std::vector<Booking> result;
    for (const auto &entry : bookings) {
        result.push_back(entry.second);
    }
    return result;
}

long long Store::room_count() const {
    return static_cast<long long>(rooms.size());
}

long long Store::booking_count() const {
    return static_cast<long long>(bookings.size());
}
