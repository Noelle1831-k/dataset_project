#include "app.hpp"

std::string cmd_add_car(State &state, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    if (!valid_id(args[0])) {
        return "ERR DOMAIN";
    }
    int hp = 0;
    int mass = 0;
    int grip = 0;
    if (!parse_bounded(args[1], 0, 1200, hp) ||
        !parse_bounded(args[2], 100, 3000, mass) ||
        !parse_bounded(args[3], 0, 10000, grip)) {
        return "ERR DOMAIN";
    }
    int mode = mode_index(args[4]);
    if (mode < 0) {
        return "ERR DOMAIN";
    }
    if (state.find_car(args[0]) != NULL) {
        return "ERR DUP_CAR";
    }
    if ((int)state.cars.size() >= MAX_CARS) {
        return "ERR DOMAIN";
    }
    hist.push(state);
    state.cars.push_back(Car(args[0], hp, mass, grip, mode));
    return "OK " + args[0];
}

std::string cmd_tune(State &state, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    Car *car = state.find_car(args[0]);
    if (car == NULL) {
        return "ERR NO_CAR";
    }
    int amount = 0;
    if (!parse_bounded(args[1], 1, 50, amount)) {
        return "ERR DOMAIN";
    }
    hist.push(state);
    car->tuned += amount;
    if (car->tuned > 100) {
        car->tuned = 100;
    }
    return "OK " + car->cid + " " + std::to_string(car->tuned);
}

std::string cmd_race(State &state, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    int rid = 0;
    if (!parse_bounded(args[0], 1, 1000000000, rid)) {
        return "ERR DOMAIN";
    }
    if (rid <= max_rid(state)) {
        return "ERR DUP_RACE";
    }
    Car *car = state.find_car(args[1]);
    if (car == NULL) {
        return "ERR NO_CAR";
    }
    int track = track_index(args[2]);
    if (track < 0) {
        return "ERR BAD_TRACK";
    }
    int ticks = 0;
    int laps = 0;
    if (!parse_bounded(args[3], 1, 600, ticks) ||
        !parse_bounded(args[4], 1, 9, laps)) {
        return "ERR DOMAIN";
    }
    if ((int)state.races.size() >= MAX_RACES) {
        return "ERR DOMAIN";
    }
    int weather = weather_for(state, track);
    long long total = simulate(car->hp, car->mass, car->grip, car->mode, car->tuned,
                               track, ticks, laps, weather);
    hist.push(state);
    state.races.push_back(Race(rid, car->cid, track, ticks, laps, total));
    return "OK " + std::to_string(rid) + " " + std::to_string(total);
}

std::string cmd_weather(State &state, History &hist, const std::vector<std::string> &args) {
    if (args.size() == 1) {
        int code = weather_index(args[0]);
        if (code < 0) {
            return "ERR DOMAIN";
        }
        hist.push(state);
        state.weather = code;
        return "OK " + std::string(WEATHER_NAMES[code]);
    }
    if (args.size() == 2) {
        int track = track_index(args[0]);
        if (track < 0) {
            return "ERR BAD_TRACK";
        }
        int code = weather_index(args[1]);
        if (code < 0) {
            return "ERR DOMAIN";
        }
        hist.push(state);
        state.overrides[track] = code;
        return "OK " + std::string(WEATHER_NAMES[code]);
    }
    return "ERR ARGS";
}
