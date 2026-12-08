#include "common.hpp"

using namespace std;

namespace engine {

vector<string> op_register(Registry &reg, Journal &log,
                           const vector<string> &args) {
    if (args.size() != 4) {
        throw ProtocolError("ERR SYNTAX");
    }
    const string vid = parse_word(args[0], 1, 24);
    if (!valid_mode(args[1])) {
        throw ProtocolError("ERR BADARG");
    }
    const string route = parse_word(args[2], 1, 16);
    const i64 capacity = parse_int(args[3], kCapMin, kCapMax);
    if (registry_has(reg, vid)) {
        throw ProtocolError("ERR EXISTS");
    }
    journal_record(log, vid, nullptr);
    registry_add(reg, make_vehicle(vid, args[1], route, capacity));
    return {"OK REGISTER " + vid};
}

vector<string> op_update(Registry &reg, Journal &log,
                         const vector<string> &args) {
    if (args.size() != 4) {
        throw ProtocolError("ERR SYNTAX");
    }
    const string vid = parse_word(args[0], 1, 24);
    Vehicle *vehicle = registry_find(reg, vid);
    if (vehicle == nullptr) {
        throw ProtocolError("ERR NOTFOUND");
    }
    const i64 stop = parse_int(args[1], kMinStopIndex, kMaxStopIndex);
    const i64 delay = parse_int(args[2], kMinDelaySec, kMaxDelaySec);
    const i64 passengers = parse_int(args[3], 0, vehicle->capacity);
    if (!passengers_fit(*vehicle, passengers)) {
        throw ProtocolError("ERR BADARG");
    }
    const Vehicle snapshot = *vehicle;
    journal_record(log, vid, &snapshot);
    vehicle->stop_index = stop;
    vehicle->delay_sec = delay;
    vehicle->passengers = passengers;
    const string status = status_of(*vehicle);
    const i64 score = score_of(*vehicle);
    return {"OK UPDATE " + vid + " " + status + " " + to_string(score)};
}

vector<string> op_remove(Registry &reg, Journal &log,
                         const vector<string> &args) {
    if (args.size() != 1) {
        throw ProtocolError("ERR SYNTAX");
    }
    const string vid = parse_word(args[0], 1, 24);
    const Vehicle *vehicle = registry_find(reg, vid);
    if (vehicle == nullptr) {
        throw ProtocolError("ERR NOTFOUND");
    }
    const Vehicle snapshot = *vehicle;
    journal_record(log, vid, &snapshot);
    registry_drop(reg, vid);
    return {"OK REMOVE " + vid};
}

vector<string> op_rollback(Registry &reg, Journal &log,
                           const vector<string> &args) {
    if (args.size() != 1) {
        throw ProtocolError("ERR SYNTAX");
    }
    const i64 count = parse_int(args[0], 1, kMaxRollback);
    const i64 pending = journal_remaining(log);
    if (pending == 0) {
        throw ProtocolError("ERR EMPTY");
    }
    if (count > pending) {
        throw ProtocolError("ERR RANGE");
    }
    const i64 restored = journal_replay(log, reg, count);
    const i64 left = journal_remaining(log);
    return {"OK ROLLBACK " + to_string(restored) + " " + to_string(left)};
}

}  // namespace engine
