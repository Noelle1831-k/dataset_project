#include "app.hpp"

#include <map>
#include <string>
#include <utility>
#include <vector>

using namespace std;

void reset_state(RaceState &state, int track_len, int energy) {
    state.initialized = true;
    state.track_len = track_len;
    state.base_energy = energy;
    state.tick = 0;
    state.total_steps = 0;
    state.vehicles.clear();
    state.hazards.clear();
    state.undo.clear();
}

int add_vehicle(RaceState &state, const string &vid, int accel, int handling, int mass) {
    if (state.vehicles.count(vid) > 0) {
        return 1;
    }
    if (static_cast<int>(state.vehicles.size()) >= MAX_VEHICLES) {
        return 2;
    }
    Vehicle veh;
    veh.id = vid;
    veh.accel = accel;
    veh.handling = handling;
    veh.mass = mass;
    veh.energy = state.base_energy;
    state.vehicles[vid] = veh;
    return 0;
}

Vehicle *find_vehicle(RaceState &state, const string &vid) {
    auto it = state.vehicles.find(vid);
    if (it == state.vehicles.end()) {
        return nullptr;
    }
    return &it->second;
}

int hazard_level(const RaceState &state, int sector) {
    auto it = state.hazards.find(sector);
    if (it == state.hazards.end()) {
        return 0;
    }
    return it->second;
}

void set_hazard(RaceState &state, int sector, int level) {
    int old = hazard_level(state, sector);
    if (level > old) {
        state.hazards[sector] = level;
    }
}

void capture(RaceState &state, const string &label) {
    Snapshot snap;
    snap.label = label;
    snap.track_len = state.track_len;
    snap.base_energy = state.base_energy;
    snap.tick = state.tick;
    snap.total_steps = state.total_steps;
    for (const auto &entry : state.vehicles) {
        snap.vehicles.push_back(entry.second);
    }
    for (const auto &entry : state.hazards) {
        snap.hazards.push_back(make_pair(entry.first, entry.second));
    }
    state.undo.push_back(snap);
    while (static_cast<int>(state.undo.size()) > UNDO_LIMIT) {
        state.undo.erase(state.undo.begin());
    }
}

string restore(RaceState &state) {
    if (state.undo.empty()) {
        return "";
    }
    Snapshot snap = state.undo.back();
    state.undo.pop_back();
    state.track_len = snap.track_len;
    state.base_energy = snap.base_energy;
    state.tick = snap.tick;
    state.total_steps = snap.total_steps;
    state.vehicles.clear();
    for (size_t i = 0; i < snap.vehicles.size(); ++i) {
        const Vehicle &veh = snap.vehicles[i];
        state.vehicles[veh.id] = veh;
    }
    state.hazards.clear();
    for (size_t k = 0; k < snap.hazards.size(); ++k) {
        state.hazards[snap.hazards[k].first] = snap.hazards[k].second;
    }
    return snap.label;
}

vector<string> vehicle_ids(const RaceState &state) {
    vector<string> ids;
    for (const auto &entry : state.vehicles) {
        ids.push_back(entry.first);
    }
    return ids;
}

int vehicle_score(const Vehicle &veh, int track_len) {
    int value = veh.pos * 100 + veh.speed * 10 + veh.energy * 2 - veh.spins * 50;
    if (veh.status == "FINISHED") {
        value += track_len * 50 + 5000 - veh.finish_tick * 10;
    }
    if (value < 0) {
        return 0;
    }
    return value;
}
