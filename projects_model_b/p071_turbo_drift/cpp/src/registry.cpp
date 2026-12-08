#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Car &car) {
    if (static_cast<i64>(cars_.size()) >= MAX_CARS) return false;
    cars_[car.car_id] = car;
    return true;
}

Car *Registry::get(const string &car_id) {
    auto found = cars_.find(car_id);
    return found == cars_.end() ? nullptr : &found->second;
}

const Car *Registry::get(const string &car_id) const {
    auto found = cars_.find(car_id);
    return found == cars_.end() ? nullptr : &found->second;
}

bool Registry::has(const string &car_id) const { return cars_.count(car_id) != 0; }
size_t Registry::count() const { return cars_.size(); }
void Registry::note_run() { runs_ += 1; }
i64 Registry::run_count() const { return runs_; }

vector<Car> Registry::all_cars() const {
    vector<Car> result;
    for (const auto &entry : cars_) result.push_back(entry.second);
    return result;
}

map<string, Car> Registry::snapshot() const {
    map<string, Car> copy;
    for (const auto &entry : cars_) copy[entry.first] = clone_car(entry.second);
    return copy;
}

void Registry::restore(const map<string, Car> &snapshot_map) {
    cars_ = snapshot_map;
    runs_ = 0;
    for (const auto &entry : cars_) runs_ += entry.second.runs;
}
