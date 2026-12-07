#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Workspace OperationEngine::register_workspace(const string &wid, const string &zone,
                                             const string &seats_token,
                                             const string &occupied_token) {
    if (!valid_identifier(wid) || !valid_identifier(zone)) {
        throw ProtocolError("BAD_ID");
    }
    i64 seats = parse_int(seats_token, 1, 1000);
    i64 occupied = parse_int(occupied_token, 0, seats);
    Workspace workspace = create_workspace(wid, zone, static_cast<int>(seats),
                                           static_cast<int>(occupied));
    registry_.add(workspace);
    journal_.record(wid, nullptr, "REGISTER");
    return workspace;
}

Workspace OperationEngine::update_workspace(
    const string &wid, const map<string, string> &fields) {
    for (const auto &field : fields) {
        if (field.first != "zone" && field.first != "seats" && field.first != "occupied") {
            throw ProtocolError("BAD_FIELD");
        }
    }
    Workspace old = registry_.get(wid);
    string zone = old.zone;
    int seats = old.seats;
    int occupied = old.occupied;
    auto zone_field = fields.find("zone");
    if (zone_field != fields.end()) {
        if (!valid_identifier(zone_field->second)) {
            throw ProtocolError("BAD_ID");
        }
        zone = zone_field->second;
    }
    auto seats_field = fields.find("seats");
    if (seats_field != fields.end()) {
        seats = checked_seats(parse_int(seats_field->second));
    }
    auto occupied_field = fields.find("occupied");
    if (occupied_field != fields.end()) {
        occupied = static_cast<int>(parse_int(occupied_field->second));
    }
    occupied = checked_occupied(occupied, seats);
    Workspace updated = create_workspace(wid, zone, seats, occupied);
    registry_.replace(updated);
    journal_.record(wid, &old, "UPDATE");
    return updated;
}

Workspace OperationEngine::remove_workspace(const string &wid) {
    Workspace old = registry_.get(wid);
    registry_.remove(wid);
    journal_.record(wid, &old, "REMOVE");
    return old;
}

size_t OperationEngine::rollback(size_t steps) {
    if (steps == 0 || steps > journal_.remaining()) {
        throw ProtocolError("ROLLBACK_RANGE");
    }
    for (size_t index = 0; index < steps; ++index) {
        JournalEntry entry = journal_.pop();
        if (!entry.has_before) {
            registry_.remove(entry.wid);
        } else if (registry_.contains(entry.wid)) {
            registry_.replace(entry.before);
        } else {
            registry_.add(entry.before);
        }
    }
    return steps;
}

size_t OperationEngine::journal_remaining() const {
    return journal_.remaining();
}
