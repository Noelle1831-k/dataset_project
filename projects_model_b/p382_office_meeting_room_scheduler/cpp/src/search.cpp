#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status availableRooms(const Registry &registry, i64 start, i64 duration, i64 seats,
                      bool hasFloor, i64 floor, vector<Room> &out) {
    // Apply seat, floor, and calendar predicates in a deterministic order.
    out.clear();
    Status status = validateWindow(start, duration, true, seats);
    if (status != Status::Ok) {
        return status;
    }
    if (hasFloor && (floor < MIN_FLOOR || floor > MAX_FLOOR)) {
        return Status::Range;
    }
    for (const string &roomId : registry.roomIds()) {
        Room room;
        status = registry.getRoom(roomId, room);
        if (status != Status::Ok) {
            return status;
        }
        if (room.capacity < seats) {
            continue;
        }
        if (hasFloor && room.floor != floor) {
            continue;
        }
        if (!registry.isAvailable(roomId, start, duration)) {
            continue;
        }
        out.push_back(room);
    }
    std::sort(out.begin(), out.end(), [](const Room &left, const Room &right) {
        if (left.floor != right.floor) {
            return left.floor < right.floor;
        }
        if (left.capacity != right.capacity) {
            return left.capacity < right.capacity;
        }
        return left.roomId < right.roomId;
    });
    return Status::Ok;
}

Status leaderboardRows(const Registry &registry, i64 limit, i64 from, i64 to,
                       vector<RankRow> &out) {
    // Clip bookings to the report window, then rank with lexical tie breaks.
    out.clear();
    if (limit < 1 || limit > 50) {
        return Status::Range;
    }
    if (from < 0 || to > WEEK_MINUTES || from >= to) {
        return Status::Range;
    }
    const i64 window = to - from;
    for (const string &roomId : registry.roomIds()) {
        RankRow row;
        row.roomId = roomId;
        row.minutes = registry.bookedMinutes(roomId, from, to);
        row.utilBp = utilizationBp(row.minutes, window);
        out.push_back(row);
    }
    std::sort(out.begin(), out.end(), [](const RankRow &left, const RankRow &right) {
        if (left.minutes != right.minutes) {
            return left.minutes > right.minutes;
        }
        return left.roomId < right.roomId;
    });
    if (static_cast<size_t>(limit) < out.size()) {
        out.resize(static_cast<size_t>(limit));
    }
    return Status::Ok;
}

} // namespace engine
