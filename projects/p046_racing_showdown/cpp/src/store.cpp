#include "app.hpp"

using namespace std;

Eff car_effective(const Car &car) {
    Eff eff;
    eff.power = car.power + 2 * car.level;
    if (car.klass == "formula") {
        eff.power += 3 * car.level;
    }
    eff.grip = car.grip + car.level;
    eff.mass = car.weight - 2 * car.level;
    if (eff.mass < 1) {
        eff.mass = 1;
    }
    return eff;
}

string build_car(const vector<string> &args, Car &out) {
    if (args.size() != 5) {
        return "BAD_ARG";
    }
    if (!valid_id(args[0])) {
        return "BAD_ID";
    }
    if (!valid_class(args[1])) {
        return "BAD_CLASS";
    }
    long long power = 0;
    long long grip = 0;
    long long weight = 0;
    if (!parse_int(args[2], power) || !parse_int(args[3], grip) ||
        !parse_int(args[4], weight)) {
        return "BAD_ATTR";
    }
    if (!in_range(power, 1, 999) || !in_range(grip, 1, 999) ||
        !in_range(weight, 1, 999)) {
        return "BAD_ATTR";
    }
    out.cid = args[0];
    out.klass = args[1];
    out.power = power;
    out.grip = grip;
    out.weight = weight;
    out.level = 0;
    out.slots = 0;
    return "";
}

Car *garage_get(Garage &garage, const string &cid) {
    map<string, Car>::iterator it = garage.cars.find(cid);
    if (it == garage.cars.end()) {
        return nullptr;
    }
    return &it->second;
}

void garage_insert(Garage &garage, const Car &car) {
    garage.cars[car.cid] = car;
}

bool garage_remove(Garage &garage, const string &cid) {
    map<string, Car>::iterator it = garage.cars.find(cid);
    if (it == garage.cars.end()) {
        return false;
    }
    garage.cars.erase(it);
    return true;
}

long long garage_drop_races(Garage &garage, const string &cid) {
    vector<RaceEntry> kept;
    long long dropped = 0;
    for (size_t i = 0; i < garage.races.size(); ++i) {
        if (garage.races[i].id == cid) {
            dropped += 1;
        } else {
            kept.push_back(garage.races[i]);
        }
    }
    garage.races = kept;
    return dropped;
}

RaceEntry garage_pop_race(Garage &garage) {
    RaceEntry record;
    record.id = "";
    record.time = 0;
    record.score = 0;
    record.dist = 0;
    if (garage.races.empty()) {
        return record;
    }
    record = garage.races.back();
    garage.races.pop_back();
    return record;
}

vector<string> garage_sorted_ids(const Garage &garage) {
    vector<string> ids;
    map<string, Car>::const_iterator it = garage.cars.begin();
    while (it != garage.cars.end()) {
        ids.push_back(it->first);
        ++it;
    }
    return ids;
}

void garage_totals(const Garage &garage, long long &cars, long long &races,
                   long long &upgrades, long long &feats) {
    cars = static_cast<long long>(garage.cars.size());
    races = static_cast<long long>(garage.races.size());
    upgrades = 0;
    feats = 0;
    map<string, Car>::const_iterator it = garage.cars.begin();
    while (it != garage.cars.end()) {
        upgrades += it->second.level;
        feats += it->second.slots;
        ++it;
    }
}
