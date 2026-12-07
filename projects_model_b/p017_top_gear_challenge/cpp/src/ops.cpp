#include "common.hpp"

#include <string>
#include <vector>

using namespace std;

namespace engine {

vector<string> Engine::init(const Fields &fields) {
    rejectUnknown(fields, {"track", "laps", "limit"});
    string track = decodeWordOr(fields, "track", 1, 24, "monza");
    i64 laps = decodeIntOr(fields, "laps", 1, 9, 3);
    i64 limit = decodeIntOr(fields, "limit", 50, 20000, 900);
    registry.reset(track, laps, limit);
    journal.clear();
    return {"OK INIT track=" + track + " laps=" + to_string(laps) +
            " limit=" + to_string(limit) + " target=" +
            to_string(registry.session().targetDistance())};
}

vector<string> Engine::registerCar(const Fields &fields) {
    rejectUnknown(fields, {"id", "name", "speed", "grip", "fuel"});
    requireKeys(fields, {"id", "name", "speed", "grip", "fuel"});
    string cid = decodeId(fields, "id", 1, 16);
    string name = decodeWord(fields, "name", 1, 16);
    i64 speed = decodeInt(fields, "speed", 10, 400);
    i64 grip = decodeInt(fields, "grip", 0, 100);
    i64 fuel = decodeInt(fields, "fuel", 10, 999);
    if (!registry.hasSession()) {
        throw Fault("STATE");
    }
    if (registry.find(cid) != nullptr) {
        throw Fault("DUP");
    }
    registry.add(buildCar(cid, name, speed, grip, fuel));
    return {"OK REGISTER id=" + cid + " speed=" + to_string(speed) + " grip=" +
            to_string(grip) + " fuel=" + to_string(fuel)};
}

vector<string> Engine::move(const Fields &fields) {
    rejectUnknown(fields, {"id", "dist", "mode"});
    requireKeys(fields, {"id", "dist"});
    string cid = decodeId(fields, "id", 1, 16);
    i64 dist = decodeInt(fields, "dist", 1, 500);
    string mode = decodeChoice(fields, "mode", kModeNames, "normal");
    if (!registry.hasSession()) {
        throw Fault("STATE");
    }
    Car *car = registry.find(cid);
    if (car == nullptr) {
        throw Fault("NOTFOUND");
    }
    if (!car->active()) {
        throw Fault("STATE");
    }
    ModeRule table = modeOf(mode);
    i64 cap = (car->speed * table.mult) / 100;
    i64 actual = dist < cap ? dist : cap;
    i64 fuel_cost = (actual * table.fuelNum) / 10;
    if (car->fuel < fuel_cost) {
        car->status = kStatusOutOfFuel;
        throw Fault("FUEL");
    }
    i64 wear_total = car->wear + actual / table.wearDiv;
    if (wear_total >= 100) {
        car->wear = 100;
        car->status = kStatusWorn;
        throw Fault("WORN");
    }
    Snapshot snap = snapshotOf(*car);
    journal.push(snap);
    i64 ticks_added = (actual * 100) / car->speed + (100 - car->grip) / 5 + table.lat;
    car->dist += actual;
    car->ticks += ticks_added;
    car->fuel -= fuel_cost;
    car->wear = wear_total;
    car->moves += 1;
    if (actual == cap) {
        car->bonus += table.bonus;
    }
    i64 bands = car->dist / 250 - snap.dist / 250;
    if (bands > 0) {
        car->bonus += bands * 25;
    }
    Session &session = registry.session();
    if (car->dist >= session.targetDistance()) {
        car->status = car->ticks <= session.limit ? kStatusFinished : kStatusTimeout;
    }
    session.moves += 1;
    return {"OK MOVE id=" + car->cid + " dist=" + to_string(actual) +
            " ticks=" + to_string(ticks_added) + " fuel=" + to_string(car->fuel) +
            " wear=" + to_string(car->wear) + " bonus=" + to_string(car->bonus) +
            " status=" + car->status};
}

vector<string> Engine::undo(const Fields &fields) {
    rejectUnknown(fields, {"n"});
    i64 count = decodeIntOr(fields, "n", 1, 100, 1);
    if (!registry.hasSession()) {
        throw Fault("STATE");
    }
    vector<Snapshot> picked;
    if (!journal.takeBack(count, picked)) {
        throw Fault("RANGE");
    }
    i64 restored = 0;
    for (const Snapshot &snap : picked) {
        Car *car = registry.find(snap.cid);
        if (car != nullptr) {
            restoreCar(*car, snap);
            restored += 1;
        }
    }
    registry.session().undos += 1;
    return {"OK UNDO n=" + to_string(count) + " restored=" + to_string(restored)};
}

vector<string> Engine::score(const Fields &fields) {
    rejectUnknown(fields, {"id"});
    requireKeys(fields, {"id"});
    string cid = decodeId(fields, "id", 1, 16);
    if (!registry.hasSession()) {
        throw Fault("STATE");
    }
    Car *car = registry.find(cid);
    if (car == nullptr) {
        throw Fault("NOTFOUND");
    }
    if (car->moves == 0) {
        throw Fault("EMPTY");
    }
    i64 value = scoreOf(*car, registry.session());
    return {"OK SCORE id=" + car->cid + " score=" + to_string(value) + " dist=" +
            to_string(car->dist) + " ticks=" + to_string(car->ticks) + " bonus=" +
            to_string(car->bonus) + " wear=" + to_string(car->wear)};
}

vector<string> Engine::state(const Fields &fields) {
    rejectUnknown(fields, {});
    if (!registry.hasSession()) {
        throw Fault("STATE");
    }
    return snapshotLines(registry);
}

}  // namespace engine
