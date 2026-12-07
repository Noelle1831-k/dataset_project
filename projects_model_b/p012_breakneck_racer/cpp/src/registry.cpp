#include "common.hpp"

namespace engine {

using namespace std;

Car *Repository::find(const string &car_id) {
    auto it = cars_.find(car_id);
    return it == cars_.end() ? nullptr : &it->second;
}

Car &Repository::get(const string &car_id) {
    auto it = cars_.find(car_id);
    if (it == cars_.end()) {
        throw Fault("NOT_FOUND");
    }
    return it->second;
}

void Repository::add(const Car &car) {
    if (cars_.size() >= MAX_CARS) {
        throw Fault("LIMIT");
    }
    if (cars_.count(car.car_id) != 0) {
        throw Fault("DUP");
    }
    cars_[car.car_id] = car;
}

void Repository::remove(const string &car_id) {
    cars_.erase(car_id);
}

void Repository::restore(const Car &car) {
    cars_[car.car_id] = car;
}

vector<Car> Repository::cars() const {
    vector<Car> values;
    values.reserve(cars_.size());
    for (const auto &entry : cars_) {
        values.push_back(entry.second);
    }
    sort(values.begin(), values.end(), [](const Car &left, const Car &right) {
        return left.car_id < right.car_id;
    });
    return values;
}

size_t Repository::size() const {
    return cars_.size();
}

size_t Repository::result_count() const {
    return results_.size();
}

void Repository::append_result(const RaceResult &result) {
    if (results_.size() >= MAX_RESULTS) {
        throw Fault("LIMIT");
    }
    results_.push_back(result);
}

void Repository::truncate_results(size_t count) {
    if (count < results_.size()) {
        results_.resize(count);
    }
}

i64 Repository::total_points() const {
    i64 total = 0;
    for (const auto &entry : cars_) {
        total += entry.second.points;
    }
    return total;
}

i64 Repository::total_races() const {
    i64 total = 0;
    for (const auto &entry : cars_) {
        total += entry.second.races;
    }
    return total;
}

} // namespace engine
