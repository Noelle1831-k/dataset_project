#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status Registry::addRoom(const Room &room) {
    // Duplicate and inventory limits are repository-level invariants.
    if (rooms_.count(room.roomId) != 0) {
        return Status::Exists;
    }
    if (rooms_.size() >= MAX_ROOMS) {
        return Status::Limit;
    }
    rooms_.emplace(room.roomId, room);
    return Status::Ok;
}

Status Registry::getRoom(const string &roomId, Room &out) const {
    auto found = rooms_.find(roomId);
    if (found == rooms_.end()) {
        return Status::NotFound;
    }
    out = found->second;
    return Status::Ok;
}

Status Registry::addBooking(const Booking &booking) {
    // The sequence only advances after a successful insertion.
    if (bookings_.size() >= MAX_BOOKINGS) {
        return Status::Limit;
    }
    bookings_.emplace(booking.bookingId, booking);
    ++nextBooking_;
    return Status::Ok;
}

Status Registry::getBooking(const string &bookingId, Booking &out) const {
    auto found = bookings_.find(bookingId);
    if (found == bookings_.end()) {
        return Status::NotFound;
    }
    out = found->second;
    return Status::Ok;
}

Status Registry::removeBooking(const string &bookingId, Booking &out) {
    auto found = bookings_.find(bookingId);
    if (found == bookings_.end()) {
        return Status::NotFound;
    }
    out = found->second;
    bookings_.erase(found);
    return Status::Ok;
}

string Registry::nextBookingId() const {
    return "B" + std::to_string(nextBooking_);
}

vector<string> Registry::roomIds() const {
    // Lexical ordering makes unordered storage deterministic at the boundary.
    vector<string> ids;
    ids.reserve(rooms_.size());
    for (const auto &entry : rooms_) {
        ids.push_back(entry.first);
    }
    std::sort(ids.begin(), ids.end());
    return ids;
}

vector<Booking> Registry::bookingsFor(const string &roomId) const {
    vector<Booking> rows;
    for (const auto &entry : bookings_) {
        if (entry.second.roomId == roomId) {
            rows.push_back(entry.second);
        }
    }
    return rows;
}

bool Registry::isAvailable(const string &roomId, i64 start, i64 duration) const {
    // Scan active reservations using exact half-open intersection rules.
    for (const auto &entry : bookings_) {
        const Booking &booking = entry.second;
        if (booking.roomId == roomId && overlaps(start, duration, booking.start, booking.duration)) {
            return false;
        }
    }
    return true;
}

i64 Registry::bookedMinutes(const string &roomId, i64 from, i64 to) const {
    // Clip each reservation to the report window before accumulation.
    i64 total = 0;
    for (const auto &entry : bookings_) {
        const Booking &booking = entry.second;
        if (booking.roomId != roomId) {
            continue;
        }
        const i64 left = std::max(booking.start, from);
        const i64 right = std::min(booking.end(), to);
        if (right > left) {
            total += right - left;
        }
    }
    return total;
}

i64 Registry::bookingCount(const string &roomId) const {
    i64 count = 0;
    for (const auto &entry : bookings_) {
        if (entry.second.roomId == roomId) {
            ++count;
        }
    }
    return count;
}

Snapshot Registry::snapshot() const {
    // Containers are copied by value so undo cannot alias live entities.
    Snapshot copy;
    copy.rooms = rooms_;
    copy.bookings = bookings_;
    copy.nextBooking = nextBooking_;
    return copy;
}

void Registry::restore(const Snapshot &snapshot) {
    // Replacement is atomic from the caller's perspective.
    rooms_ = snapshot.rooms;
    bookings_ = snapshot.bookings;
    nextBooking_ = snapshot.nextBooking;
}

} // namespace engine
