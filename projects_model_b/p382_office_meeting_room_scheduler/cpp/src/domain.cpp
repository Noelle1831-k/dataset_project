#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status validateRoomFields(i64 capacity, i64 floor) {
    // Capacity and floor bounds match the protocol's visible inventory rules.
    if (capacity < MIN_CAPACITY || capacity > MAX_CAPACITY) {
        return Status::Range;
    }
    if (floor < MIN_FLOOR || floor > MAX_FLOOR) {
        return Status::Range;
    }
    return Status::Ok;
}

Status validateWindow(i64 start, i64 duration, bool hasSeats, i64 seats) {
    // Every interval is half-open and must fit inside the 10080-minute week.
    if (start < 0 || duration < MIN_DURATION || duration > MAX_DURATION) {
        return Status::Range;
    }
    if (start > WEEK_MINUTES - duration) {
        return Status::Range;
    }
    if (hasSeats && (seats < MIN_CAPACITY || seats > MAX_CAPACITY)) {
        return Status::Range;
    }
    return Status::Ok;
}

Status validateHost(const string &host) {
    // Host labels remain short and use the same safe identifier alphabet.
    if (host.empty() || host.size() > 16) {
        return Status::BadArg;
    }
    for (char ch : host) {
        unsigned char code = static_cast<unsigned char>(ch);
        if (std::isalnum(code) == 0 && ch != '_' && ch != '-') {
            return Status::BadArg;
        }
    }
    return Status::Ok;
}

Room makeRoom(const string &roomId, i64 capacity, i64 floor) {
    // Construction assumes callers have already validated field bounds.
    Room room;
    room.roomId = roomId;
    room.capacity = capacity;
    room.floor = floor;
    return room;
}

Booking makeBooking(const string &bookingId, const string &roomId,
                    i64 start, i64 duration, const string &host) {
    // Construction assumes callers have already validated the interval.
    Booking booking;
    booking.bookingId = bookingId;
    booking.roomId = roomId;
    booking.start = start;
    booking.duration = duration;
    booking.host = host;
    return booking;
}

bool overlaps(i64 leftStart, i64 leftDuration, i64 rightStart, i64 rightDuration) {
    // Touching endpoints do not overlap in half-open scheduling semantics.
    return leftStart < rightStart + rightDuration && rightStart < leftStart + leftDuration;
}

} // namespace engine
