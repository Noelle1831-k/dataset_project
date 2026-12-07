#include "app.hpp"

#include <map>
#include <string>
#include <vector>

using namespace std;

Lines apply_add(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 4)) {
        return {"ERR ARGS"};
    }
    string vid;
    if (!parse_id(args[0], vid)) {
        return {"ERR ID"};
    }
    string err;
    int accel = 0;
    int handling = 0;
    int mass = 0;
    if (read_bounded(args[1], 1, 100, accel, err) != 0) {
        return {err};
    }
    if (read_bounded(args[2], 1, 100, handling, err) != 0) {
        return {err};
    }
    if (read_bounded(args[3], 1, 100, mass, err) != 0) {
        return {err};
    }
    int outcome = add_vehicle(state, vid, accel, handling, mass);
    if (outcome == 1) {
        return {"ERR DUP"};
    }
    if (outcome == 2) {
        return {"ERR RANGE"};
    }
    Vehicle *veh = find_vehicle(state, vid);
    return {"OK ADD " + vid + " " + to_string(veh->energy)};
}

Lines apply_hazard(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 2)) {
        return {"ERR ARGS"};
    }
    int sector = 0;
    if (!parse_int(args[0], sector)) {
        return {"ERR ARGS"};
    }
    if (sector < 0 || sector > state.track_len) {
        return {"ERR SECTOR"};
    }
    int level = 0;
    if (!parse_int(args[1], level)) {
        return {"ERR ARGS"};
    }
    if (level < 1 || level > 100) {
        return {"ERR RANGE"};
    }
    if (static_cast<int>(state.hazards.size()) >= MAX_HAZARDS &&
        state.hazards.count(sector) == 0) {
        return {"ERR RANGE"};
    }
    set_hazard(state, sector, level);
    int stored = hazard_level(state, sector);
    int total = static_cast<int>(state.hazards.size());
    return {"OK HAZARD " + to_string(sector) + " " + to_string(stored) + " " +
            to_string(total)};
}

Lines apply_step(RaceState &state, const vector<string> &args) {
    if (!arity_ok(args, 4)) {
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
    if (veh->status == "FINISHED") {
        return {"ERR FINISHED"};
    }
    string err;
    int throttle = 0;
    int steer = 0;
    int boost = 0;
    if (read_bounded(args[1], 0, 100, throttle, err) != 0) {
        return {err};
    }
    if (read_bounded(args[2], -100, 100, steer, err) != 0) {
        return {err};
    }
    if (read_bounded(args[3], 0, 1, boost, err) != 0) {
        return {err};
    }

    int eff = veh->accel + veh->handling / 4;
    int gain = (throttle * eff) / 100;
    int drag = veh->mass / 10 + veh->speed / 40;
    int nxt = veh->speed + gain - drag;
    if (nxt < 0) {
        nxt = 0;
    }
    int turn = steer < 0 ? -steer : steer;
    if (veh->handling < turn) {
        nxt -= turn / 25;
        if (nxt < 0) {
            nxt = 0;
        }
    }
    int cost = 1 + throttle / 25 + turn / 50;
    if (veh->energy < cost) {
        return {"ERR ENERGY"};
    }
    veh->energy -= cost;
    if (boost == 1 && veh->energy >= 10) {
        nxt += veh->handling / 2 + 5;
        veh->energy -= 10;
    }
    if (nxt > SPEED_CAP) {
        nxt = SPEED_CAP;
    }
    veh->speed = nxt;
    veh->pos += 1 + nxt / 100;
    state.tick += 1;
    state.total_steps += 1;
    if (veh->pos >= state.track_len) {
        veh->pos = state.track_len;
        if (veh->status != "FINISHED") {
            veh->status = "FINISHED";
            veh->finish_tick = state.tick;
        }
    } else {
        veh->status = "RUNNING";
    }
    int level = hazard_level(state, veh->pos);
    if (level > 0) {
        veh->energy -= level;
        if (veh->energy < 0) {
            veh->energy = 0;
        }
        veh->speed = (veh->speed * (100 - level)) / 100;
        veh->spins += 1;
    }
    return {"OK STEP " + vid + " " + to_string(veh->pos) + " " + to_string(veh->speed) +
            " " + to_string(veh->energy) + " " + veh->status};
}

Lines apply_score(RaceState &state, const vector<string> &args) {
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
    return {"SCORE " + vid + " " + to_string(score)};
}
