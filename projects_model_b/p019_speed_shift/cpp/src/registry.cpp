#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::addCar(const Car &car) {
    return cars_.emplace(car.id, car).second;
}

const Car *Registry::getCar(const string &id) const {
    auto it = cars_.find(id);
    if (it == cars_.end()) {
        return nullptr;
    }
    return &it->second;
}

bool Registry::hasCar(const string &id) const {
    return cars_.find(id) != cars_.end();
}

bool Registry::addRace(const Race &race) {
    return races_.emplace(race.id, race).second;
}

Race *Registry::getRace(const string &id) {
    auto it = races_.find(id);
    if (it == races_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Race *Registry::getRace(const string &id) const {
    auto it = races_.find(id);
    if (it == races_.end()) {
        return nullptr;
    }
    return &it->second;
}

Entrant *Registry::entrant(Race &race, const string &id) {
    auto it = race.entrants.find(id);
    if (it == race.entrants.end()) {
        return nullptr;
    }
    return &it->second;
}

size_t Registry::carCount() const {
    return cars_.size();
}

vector<Car> Registry::allCars() const {
    vector<Car> rows;
    rows.reserve(cars_.size());
    for (const auto &pair : cars_) {
        rows.push_back(pair.second);
    }
    return rows;
}
