#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::utilization_bps(const Workspace &workspace) {
    return static_cast<i64>(workspace.occupied) * BASIS_POINTS /
           static_cast<i64>(workspace.seats);
}

Workspace engine::create_workspace(const string &wid, const string &zone,
                                   int seats, int occupied) {
    if (seats < MIN_SEATS || seats > MAX_SEATS) {
        throw ProtocolError("BAD_INT");
    }
    if (occupied < 0 || occupied > seats || occupied > MAX_OCCUPIED) {
        throw ProtocolError("BAD_INT");
    }
    Workspace workspace{wid, zone, seats, occupied};
    return workspace;
}

int engine::checked_seats(i64 value) {
    if (value < MIN_SEATS || value > MAX_SEATS) {
        throw ProtocolError("BAD_INT");
    }
    return static_cast<int>(value);
}

int engine::checked_occupied(i64 value, int seats) {
    if (value < 0 || value > seats || value > MAX_OCCUPIED) {
        throw ProtocolError("BAD_INT");
    }
    return static_cast<int>(value);
}

string engine::render_workspace(const Workspace &workspace) {
    return "WS id=" + workspace.wid + " zone=" + workspace.zone +
           " seats=" + to_string(workspace.seats) +
           " occupied=" + to_string(workspace.occupied) +
           " utilization_bps=" + to_string(utilization_bps(workspace));
}
