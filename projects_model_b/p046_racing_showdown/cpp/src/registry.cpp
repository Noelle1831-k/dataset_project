#include "common.hpp"

using namespace std;
using namespace engine;

Car *Registry::find(const string &cid) {
    for (auto &car : state_->cars) {
        if (car.cid == cid) {
            return &car;
        }
    }
    return nullptr;
}

bool Registry::has(const string &cid) {
    return find(cid) != nullptr;
}

Status Registry::add(const Car &car) {
    if (has(car.cid)) {
        return Status::Duplicate;
    }
    if (state_->cars.size() >= static_cast<size_t>(MAX_CARS)) {
        return Status::BadArg;
    }
    state_->cars.push_back(car);
    return Status::Ok;
}

size_t Registry::count() const {
    return state_->cars.size();
}

size_t Registry::activeCount() const {
    size_t total = 0;
    for (const auto &car : state_->cars) {
        if (car.status == CarStatus::Active) {
            total += 1;
        }
    }
    return total;
}

size_t Registry::finishedCount() const {
    return state_->finishOrder.size();
}

i64 Registry::totalScore() const {
    i64 total = 0;
    for (const auto &car : state_->cars) {
        total += car.score;
    }
    return total;
}

size_t Registry::teamCount(const string &team) const {
    size_t total = 0;
    for (const auto &car : state_->cars) {
        if (car.team == team) {
            total += 1;
        }
    }
    return total;
}
