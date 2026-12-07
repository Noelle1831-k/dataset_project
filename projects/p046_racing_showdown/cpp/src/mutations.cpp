#include "app.hpp"

using namespace std;

static Outcome plain_outcome(const string &text) {
    Outcome outcome;
    outcome.text = text;
    outcome.hasRecord = false;
    outcome.record.action = "";
    outcome.record.id = "";
    outcome.record.prev = 0;
    outcome.record.power = 0;
    outcome.record.grip = 0;
    outcome.record.slots = 0;
    return outcome;
}

void simulate(const Car &car, long long track, long long obstacles,
              long long powerups, long long &ticks, long long &score,
              long long &dist) {
    Eff eff = car_effective(car);
    long long base = 40 + eff.power * 3 - eff.mass;
    long long target = track * 100;
    dist = 0;
    ticks = 0;
    while (dist < target) {
        ticks += 1;
        long long gain = base + (eff.grip % 7);
        if (obstacles >= 2 && ticks % obstacles == 0) {
            gain -= (ticks / obstacles) + obstacles;
        }
        if (powerups >= 2 && ticks % powerups == 0) {
            gain += eff.grip + 2;
        }
        if (gain < 1) {
            gain = 1;
        }
        dist += gain;
    }
    score = 10000 - ticks * 7 + (track / 10);
    if (score < 0) {
        score = 0;
    }
}

Outcome cmd_car(Garage &garage, const vector<string> &args) {
    Car car;
    string code = build_car(args, car);
    if (!code.empty()) {
        return error_outcome(code);
    }
    if (garage_get(garage, car.cid) != nullptr) {
        return error_outcome("DUP_CAR");
    }
    garage_insert(garage, car);
    Outcome outcome = plain_outcome("OK CAR " + car.cid + " " + car.klass);
    outcome.hasRecord = true;
    outcome.record.action = "CAR";
    outcome.record.id = car.cid;
    return outcome;
}

Outcome cmd_upgrade(Garage &garage, const vector<string> &args) {
    if (args.size() != 2) {
        return error_outcome("BAD_ARG");
    }
    long long delta = 0;
    if (!parse_int(args[1], delta)) {
        return error_outcome("BAD_ARG");
    }
    if (!in_range(delta, 1, 5)) {
        return error_outcome("BAD_ARG");
    }
    Car *car = garage_get(garage, args[0]);
    if (car == nullptr) {
        return error_outcome("NO_CAR");
    }
    if (car->level + delta > 20) {
        return error_outcome("CAP");
    }
    long long previous = car->level;
    car->level = previous + delta;
    Outcome outcome =
        plain_outcome("OK UPGRADE " + car->cid + " " + to_string(car->level));
    outcome.hasRecord = true;
    outcome.record.action = "UPGRADE";
    outcome.record.id = car->cid;
    outcome.record.prev = previous;
    return outcome;
}

Outcome cmd_race(Garage &garage, const vector<string> &args) {
    if (args.size() != 4) {
        return error_outcome("BAD_ARG");
    }
    long long track = 0;
    long long obstacles = 0;
    long long powerups = 0;
    if (!parse_int(args[1], track) || !parse_int(args[2], obstacles) ||
        !parse_int(args[3], powerups)) {
        return error_outcome("BAD_ARG");
    }
    if (!in_range(track, 100, 2000) || !in_range(obstacles, 0, 40) ||
        !in_range(powerups, 0, 40)) {
        return error_outcome("BAD_ARG");
    }
    Car *car = garage_get(garage, args[0]);
    if (car == nullptr) {
        return error_outcome("NO_CAR");
    }
    long long ticks = 0;
    long long score = 0;
    long long dist = 0;
    simulate(*car, track, obstacles, powerups, ticks, score, dist);
    RaceEntry entry;
    entry.id = car->cid;
    entry.time = ticks;
    entry.score = score;
    entry.dist = dist;
    garage.races.push_back(entry);
    Outcome outcome = plain_outcome("OK RACE " + car->cid + " time=" +
                                    to_string(ticks) + " score=" +
                                    to_string(score) + " dist=" +
                                    to_string(dist));
    outcome.hasRecord = true;
    outcome.record.action = "RACE";
    outcome.record.id = car->cid;
    return outcome;
}

Outcome cmd_feat(Garage &garage, const vector<string> &args) {
    if (args.size() != 2) {
        return error_outcome("BAD_ARG");
    }
    if (!valid_feat(args[1])) {
        return error_outcome("BAD_FEAT");
    }
    Car *car = garage_get(garage, args[0]);
    if (car == nullptr) {
        return error_outcome("NO_CAR");
    }
    if (car->slots >= 3) {
        return error_outcome("FEAT_CAP");
    }
    long long oldPower = car->power;
    long long oldGrip = car->grip;
    long long oldSlots = car->slots;
    if (args[1] == "nitro") {
        car->power = car->power + 2 > 999 ? 999 : car->power + 2;
    } else if (args[1] == "drift") {
        car->grip = car->grip + 2 > 999 ? 999 : car->grip + 2;
    } else {
        car->power = car->power + 1 > 999 ? 999 : car->power + 1;
        car->grip = car->grip + 1 > 999 ? 999 : car->grip + 1;
    }
    car->slots = oldSlots + 1;
    Outcome outcome = plain_outcome("OK FEAT " + car->cid + " " + args[1] +
                                    " slots=" + to_string(car->slots));
    outcome.hasRecord = true;
    outcome.record.action = "FEAT";
    outcome.record.id = car->cid;
    outcome.record.power = oldPower;
    outcome.record.grip = oldGrip;
    outcome.record.slots = oldSlots;
    return outcome;
}
