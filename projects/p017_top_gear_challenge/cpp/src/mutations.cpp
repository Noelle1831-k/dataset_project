#include "app.hpp"
#include <algorithm>

std::string cmd_init(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    int track_len = 0;
    int time_limit = 0;
    int fuel_cap = 0;
    if (!parse_int(args[0], 10, 100000, track_len) ||
        !parse_int(args[1], 1, 100000, time_limit) ||
        !parse_int(args[2], 1, 100000, fuel_cap)) {
        return "ERR BAD_ARGS";
    }
    reset_state(state, track_len, time_limit, fuel_cap);
    return "OK INIT " + std::to_string(track_len) + " " + std::to_string(time_limit) +
           " " + std::to_string(fuel_cap);
}

std::string cmd_add(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    const std::string &cid = args[0];
    if (!parse_id(cid)) {
        return "ERR BAD_ID";
    }
    int speed = 0;
    int eff = 0;
    if (!parse_int(args[1], 10, 500, speed) || !parse_int(args[2], 1, 100, eff)) {
        return "ERR BAD_ARGS";
    }
    if (find_index(state, cid) >= 0) {
        return "ERR DUP_ID";
    }
    if (state.cars.size() >= 64) {
        return "ERR CAPACITY";
    }
    if (!record(state, "ADD")) {
        return "ERR HISTORY_FULL";
    }
    add_car(state, cid, speed, eff);
    return "OK ADD " + cid;
}

std::string cmd_tune(State &state, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return "ERR BAD_ARGS";
    }
    const std::string &cid = args[0];
    if (!parse_id(cid)) {
        return "ERR BAD_ID";
    }
    Car *car = find_car(state, cid);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    int speed = 0;
    int eff = 0;
    if (!parse_int(args[1], 10, 500, speed) || !parse_int(args[2], 1, 100, eff)) {
        return "ERR BAD_ARGS";
    }
    if (!record(state, "TUNE")) {
        return "ERR HISTORY_FULL";
    }
    car->speed = speed;
    car->eff = eff;
    return "OK TUNE " + cid + " " + std::to_string(speed) + " " + std::to_string(eff);
}

std::string cmd_retire(State &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR BAD_ARGS";
    }
    const std::string &cid = args[0];
    if (!parse_id(cid)) {
        return "ERR BAD_ID";
    }
    int index = find_index(state, cid);
    if (index < 0) {
        return "ERR NO_CAR";
    }
    if (!record(state, "RETIRE")) {
        return "ERR HISTORY_FULL";
    }
    remove_car(state, index);
    state.retired += 1;
    return "OK RETIRE " + cid;
}

std::string cmd_drive(State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR BAD_ARGS";
    }
    const std::string &cid = args[0];
    if (!parse_id(cid)) {
        return "ERR BAD_ID";
    }
    int gear = 0;
    if (!parse_int(args[1], 1, 5, gear)) {
        return "ERR BAD_GEAR";
    }
    Car *car = find_car(state, cid);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    if (car->finished) {
        return "ERR FINISHED";
    }
    int distance = (car->speed * gear + 9) / 10;
    int fuel_used = std::max(1, (distance + car->eff - 1) / car->eff);
    if (car->fuel < fuel_used) {
        return "ERR NO_FUEL";
    }
    if (car->elapsed + gear > state.time_limit) {
        return "ERR NO_TIME";
    }
    if (!record(state, "DRIVE")) {
        return "ERR HISTORY_FULL";
    }
    int old_pos = car->pos;
    car->pos = std::min(state.track_len, old_pos + distance);
    car->elapsed += gear;
    car->fuel -= fuel_used;
    car->points += distance;
    for (int position = old_pos + 1; position <= car->pos; position += 1) {
        if (position % 6 == 0) {
            car->points += 20;
        }
        if (position % 11 == 0) {
            car->points -= 15;
            if (car->points < 0) {
                car->points = 0;
            }
        }
    }
    if (car->pos >= state.track_len) {
        car->finished = 1;
    }
    std::string status = car->finished ? "FIN" : "RUN";
    return "OK DRIVE " + cid + " " + std::to_string(car->pos) + " " +
           std::to_string(car->elapsed) + " " + std::to_string(car->fuel) + " " +
           std::to_string(car->points) + " " + status;
}
