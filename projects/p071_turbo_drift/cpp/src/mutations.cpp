#include "app.hpp"

#include <string>

std::string cmdInit(const std::vector<std::string> &tokens, Store &store) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int track = 0;
    int grip = 0;
    if (!parseIntStrict(tokens[1], track) || !parseIntStrict(tokens[2], grip)) {
        return "ERR ARG";
    }
    if (!inRange(track, 10, 10000) || !inRange(grip, 1, 100)) {
        return "ERR ARG";
    }
    resetStore(store, track, grip);
    return "OK INIT track=" + std::to_string(track) + " grip=" + std::to_string(grip);
}

std::string cmdCar(const std::vector<std::string> &tokens, Store &store) {
    if (!store.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 2 && tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    const std::string &id = tokens[1];
    if (!validId(id)) {
        return "ERR ARG";
    }
    if (tokens.size() == 2) {
        int result = removeCar(store, id);
        if (result < 0) {
            return "ERR CAR_ACTIVE";
        }
        if (result == 0) {
            return "ERR NO_CAR";
        }
        return "OK CAR id=" + id + " mode=remove";
    }
    int power = 0;
    int grip = 0;
    if (!parseIntStrict(tokens[2], power) || !parseIntStrict(tokens[3], grip)) {
        return "ERR ARG";
    }
    if (!inRange(power, 1, 1000) || !inRange(grip, 1, 100)) {
        return "ERR ARG";
    }
    bool created = false;
    if (!addCar(store, id, power, grip, created)) {
        return "ERR LIMIT";
    }
    std::string mode = created ? "add" : "update";
    return "OK CAR id=" + id + " power=" + std::to_string(power) +
           " grip=" + std::to_string(grip) + " mode=" + mode;
}

std::string cmdSelect(const std::vector<std::string> &tokens, Store &store) {
    if (!store.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 2) {
        return "ERR SYNTAX";
    }
    const std::string &id = tokens[1];
    if (!validId(id)) {
        return "ERR ARG";
    }
    if (findCar(store, id) == nullptr) {
        return "ERR NO_CAR";
    }
    store.active = id;
    return "OK SELECT id=" + id + " pos=" + std::to_string(store.pos);
}

std::string cmdDrift(const std::vector<std::string> &tokens, Store &store) {
    if (!store.ready) {
        return "ERR NO_INIT";
    }
    if (tokens.size() != 4) {
        return "ERR SYNTAX";
    }
    int speed = 0;
    int angle = 0;
    int ticks = 0;
    if (!parseIntStrict(tokens[1], speed) || !parseIntStrict(tokens[2], angle) ||
        !parseIntStrict(tokens[3], ticks)) {
        return "ERR ARG";
    }
    if (!inRange(speed, 1, 300) || !inRange(angle, 1, 90) || !inRange(ticks, 1, 20)) {
        return "ERR ARG";
    }
    if (store.active.empty()) {
        return "ERR NO_CAR";
    }
    Car *car = findCar(store, store.active);
    if (car == nullptr) {
        return "ERR NO_CAR";
    }
    int move = ((speed + 10) * ticks) / 20;
    if (move < ticks) {
        move = ticks;
    }
    if (store.pos + move > store.track) {
        return "ERR TRACK_END";
    }
    recordDrift(store, *car);
    int startScore = store.score;
    store.pos += move;
    store.seq += 1;
    int eventSeq = store.seq;
    for (int tick = 0; tick < ticks; ++tick) {
        int base = (speed * (angle + 10) * (car->grip + store.grip)) / 500;
        if (store.tire >= 80) {
            base = (base * 3) / 4;
        }
        store.combo += 1;
        if (store.combo > 10) {
            store.combo = 10;
        }
        store.score += base + store.combo * 10;
        int wear = (speed + angle) / 60;
        if (wear < 1) {
            wear = 1;
        }
        store.tire += wear;
        if (store.tire > 100) {
            store.tire = 100;
        }
    }
    if (store.pos == store.track) {
        store.score += 500 + store.combo * 25;
    }
    int gain = store.score - startScore;
    Event event;
    event.seq = eventSeq;
    event.car = car->id;
    event.speed = speed;
    event.angle = angle;
    event.ticks = ticks;
    event.gain = gain;
    event.end = store.pos;
    store.events.push_back(event);
    if (gain > car->best) {
        car->best = gain;
    }
    car->runs += 1;
    return "OK DRIFT seq=" + std::to_string(eventSeq) + " car=" + car->id +
           " gain=" + std::to_string(gain) + " pos=" + std::to_string(store.pos) +
           " score=" + std::to_string(store.score) + " combo=" + std::to_string(store.combo) +
           " tire=" + std::to_string(store.tire);
}
