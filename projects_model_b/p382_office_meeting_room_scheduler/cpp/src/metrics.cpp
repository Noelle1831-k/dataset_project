#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

i64 utilizationBp(i64 minutes, i64 windowMinutes) {
    // Explicit non-negative floor division avoids platform rounding differences.
    if (windowMinutes <= 0) {
        return 0;
    }
    return (minutes * 10000) / windowMinutes;
}

Status roomMetrics(const Registry &registry, const string &roomId, RoomMetrics &out) {
    // Assemble one room rollup without leaking storage containers to formatters.
    Status status = registry.getRoom(roomId, out.room);
    if (status != Status::Ok) {
        return status;
    }
    out.count = registry.bookingCount(roomId);
    out.minutes = registry.bookedMinutes(roomId, 0, WEEK_MINUTES);
    out.utilBp = utilizationBp(out.minutes, WEEK_MINUTES);
    return Status::Ok;
}

i64 averageMinutes(const Registry &registry) {
    // Mean duration over active bookings, truncated to an integer minute.
    i64 total = 0;
    i64 count = 0;
    for (const string &roomId : registry.roomIds()) {
        const vector<Booking> rows = registry.bookingsFor(roomId);
        for (const Booking &booking : rows) {
            total += booking.duration;
            ++count;
        }
    }
    if (count == 0) {
        return 0;
    }
    return total / count;
}

string renderRoom(const RoomMetrics &metrics) {
    const Room &room = metrics.room;
    return "OK ROOM " + room.roomId + " capacity=" + std::to_string(room.capacity) +
           " floor=" + std::to_string(room.floor) + " bookings=" +
           std::to_string(metrics.count) + " minutes=" + std::to_string(metrics.minutes) +
           " util_bp=" + std::to_string(metrics.utilBp);
}

string renderFindRow(const Room &room) {
    return "ROOM " + room.roomId + " floor=" + std::to_string(room.floor) +
           " capacity=" + std::to_string(room.capacity);
}

string renderRank(i64 position, const RankRow &row) {
    return "RANK " + std::to_string(position) + " " + row.roomId + " minutes=" +
           std::to_string(row.minutes) + " util_bp=" + std::to_string(row.utilBp);
}

string renderError(Status status) {
    return string("ERR ") + statusCode(status);
}

} // namespace engine
