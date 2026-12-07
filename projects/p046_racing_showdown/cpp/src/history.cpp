#include "app.hpp"

using namespace std;

void timeline_push(Timeline &timeline, const Outcome &outcome) {
    if (outcome.hasRecord) {
        timeline.records.push_back(outcome.record);
    }
}

string timeline_undo(Timeline &timeline, Garage &garage) {
    if (timeline.records.empty()) {
        return "";
    }
    Record record = timeline.records.back();
    timeline.records.pop_back();
    string action = record.action;
    if (action == "CAR") {
        garage_remove(garage, record.id);
        garage_drop_races(garage, record.id);
    } else if (action == "UPGRADE") {
        Car *car = garage_get(garage, record.id);
        if (car != nullptr) {
            car->level = record.prev;
        }
    } else if (action == "RACE") {
        garage_pop_race(garage);
    } else if (action == "FEAT") {
        Car *car = garage_get(garage, record.id);
        if (car != nullptr) {
            car->power = record.power;
            car->grip = record.grip;
            car->slots = record.slots;
        }
    }
    return action;
}
