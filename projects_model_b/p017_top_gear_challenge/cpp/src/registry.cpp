#include "common.hpp"

#include <string>
#include <vector>

using namespace std;

namespace engine {

Registry::Registry() : active_session_(false) {}

void Registry::reset(const string &track, i64 laps, i64 limit) {
    session_ = Session(track, laps, limit);
    active_session_ = true;
    order_.clear();
    cars_.clear();
}

bool Registry::hasSession() const {
    return active_session_;
}

Session &Registry::session() {
    return session_;
}

const Session &Registry::session() const {
    return session_;
}

void Registry::add(const Car &car) {
    cars_[car.cid] = car;
    order_.push_back(car.cid);
}

Car *Registry::find(const string &cid) {
    auto it = cars_.find(cid);
    if (it == cars_.end()) {
        return nullptr;
    }
    return &it->second;
}

const Car *Registry::find(const string &cid) const {
    auto it = cars_.find(cid);
    if (it == cars_.end()) {
        return nullptr;
    }
    return &it->second;
}

i64 Registry::count() const {
    return static_cast<i64>(order_.size());
}

vector<Car> Registry::sortedCars() const {
    vector<string> ids = order_;
    sort(ids.begin(), ids.end());
    vector<Car> out;
    out.reserve(ids.size());
    for (const string &cid : ids) {
        out.push_back(cars_.at(cid));
    }
    return out;
}

vector<Car> Registry::movedCars() const {
    vector<Car> out;
    for (const Car &car : sortedCars()) {
        if (car.moves > 0) {
            out.push_back(car);
        }
    }
    return out;
}

i64 Registry::totalMoves() const {
    i64 total = 0;
    for (const auto &entry : cars_) {
        total += entry.second.moves;
    }
    return total;
}

i64 Registry::countStatus(const string &status) const {
    i64 total = 0;
    for (const auto &entry : cars_) {
        if (entry.second.status == status) {
            total += 1;
        }
    }
    return total;
}

}  // namespace engine
