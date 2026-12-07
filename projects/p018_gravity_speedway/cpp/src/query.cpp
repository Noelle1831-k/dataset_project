#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

Lines apply_query(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 1)) {
        return {"ERR ARGS"};
    }
    string vid;
    if (!parse_id(args[0], vid)) {
        return {"ERR ID"};
    }
    Vehicle *veh = find_vehicle(state, vid);
    if (veh == nullptr) {
        return {"ERR NOVEH"};
    }
    int score = vehicle_score(*veh, state.track_len);
    string line = "VEH " + veh->id + " " + to_string(veh->pos) + " " +
                  to_string(veh->speed) + " " + to_string(veh->energy) + " " +
                  to_string(veh->accel) + " " + to_string(veh->handling) + " " +
                  to_string(veh->mass) + " " + to_string(veh->spins) + " " +
                  veh->status + " " + to_string(score);
    return {line};
}

Lines list_rows(RaceState &state) {
    Lines rows;
    vector<string> ids = vehicle_ids(state);
    for (size_t i = 0; i < ids.size(); ++i) {
        Vehicle *veh = find_vehicle(state, ids[i]);
        rows.push_back("ROW " + veh->id + " " + to_string(veh->pos) + " " +
                       to_string(veh->speed) + " " + veh->status);
    }
    return rows;
}

Lines apply_list(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 0)) {
        return {"ERR ARGS"};
    }
    Lines rows = list_rows(state);
    Lines out;
    out.push_back("LIST " + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        out.push_back(rows[i]);
    }
    return out;
}

Lines apply_track(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 0)) {
        return {"ERR ARGS"};
    }
    int hazards = static_cast<int>(state.hazards.size());
    int vehicles = static_cast<int>(state.vehicles.size());
    string line = "TRACK " + to_string(state.track_len) + " " +
                  to_string(state.base_energy) + " " + to_string(hazards) + " " +
                  to_string(vehicles) + " " + to_string(state.tick);
    return {line};
}
