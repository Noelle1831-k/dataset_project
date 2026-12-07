#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Status OperationEngine::addRoom(const ParsedLine &parsed, vector<string> &lines) {
    // Validate command shape and all fields before taking a snapshot.
    Status status = requireKeys(parsed, {"room", "capacity", "floor"}, {});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const string roomId = decodeId(parsed.args.at("room"), 12, status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 capacity = decodeInt(parsed.args.at("capacity"), status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 floor = decodeInt(parsed.args.at("floor"), status);
    if (status != Status::Ok) {
        return status;
    }
    status = validateRoomFields(capacity, floor);
    if (status != Status::Ok) {
        return status;
    }
    const Room room = makeRoom(roomId, capacity, floor);
    const Snapshot pending = registry_.snapshot();
    status = registry_.addRoom(room);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record(pending);
    lines.push_back("OK ROOM " + roomId + " capacity=" + std::to_string(capacity) +
                    " floor=" + std::to_string(floor));
    return Status::Ok;
}

Status OperationEngine::book(const ParsedLine &parsed, vector<string> &lines) {
    // Host, interval, room existence, and conflicts are checked in order.
    Status status = requireKeys(parsed, {"room", "start", "duration", "host"}, {});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const string roomId = decodeId(parsed.args.at("room"), 12, status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 start = decodeInt(parsed.args.at("start"), status);
    if (status != Status::Ok) {
        return status;
    }
    const i64 duration = decodeInt(parsed.args.at("duration"), status);
    if (status != Status::Ok) {
        return status;
    }
    const string host = decodeId(parsed.args.at("host"), 16, status);
    if (status != Status::Ok) {
        return status;
    }
    status = validateHost(host);
    if (status != Status::Ok) {
        return status;
    }
    status = validateWindow(start, duration, false, 0);
    if (status != Status::Ok) {
        return status;
    }
    Room room;
    status = registry_.getRoom(roomId, room);
    if (status != Status::Ok) {
        return status;
    }
    if (!registry_.isAvailable(roomId, start, duration)) {
        return Status::Conflict;
    }
    const string bookingId = registry_.nextBookingId();
    const Booking booking = makeBooking(bookingId, roomId, start, duration, host);
    const Snapshot pending = registry_.snapshot();
    status = registry_.addBooking(booking);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record(pending);
    lines.push_back("OK BOOK " + bookingId + " room=" + roomId + " start=" +
                    std::to_string(start) + " end=" + std::to_string(booking.end()) +
                    " host=" + host);
    return Status::Ok;
}

Status OperationEngine::cancel(const ParsedLine &parsed, vector<string> &lines) {
    // Cancellation restores only through a recorded pre-mutation snapshot.
    Status status = requireKeys(parsed, {"booking"}, {});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const string bookingId = decodeId(parsed.args.at("booking"), 12, status);
    if (status != Status::Ok) {
        return status;
    }
    Booking booking;
    status = registry_.getBooking(bookingId, booking);
    if (status != Status::Ok) {
        return status;
    }
    const Snapshot pending = registry_.snapshot();
    status = registry_.removeBooking(bookingId, booking);
    if (status != Status::Ok) {
        return status;
    }
    journal_.record(pending);
    lines.push_back("OK CANCEL " + bookingId + " room=" + booking.roomId);
    return Status::Ok;
}

Status OperationEngine::rollback(const ParsedLine &parsed, vector<string> &lines) {
    // Delegating depth checks keeps replay bounds in one module.
    Status status = requireKeys(parsed, {"steps"}, {});
    if (status != Status::Ok) {
        return status;
    }
    status = Status::Ok;
    const i64 steps = decodeInt(parsed.args.at("steps"), status);
    if (status != Status::Ok) {
        return status;
    }
    i64 applied = 0;
    status = journal_.rollback(steps, registry_, applied);
    if (status != Status::Ok) {
        return status;
    }
    lines.push_back("OK ROLLBACK steps=" + std::to_string(steps) +
                    " applied=" + std::to_string(applied));
    return Status::Ok;
}

} // namespace engine
