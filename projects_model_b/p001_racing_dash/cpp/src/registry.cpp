#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::reset()
{
    cars_.clear();
}

bool Registry::add(const Car &car)
{
    if (cars_.count(car.car_id) != 0) {
        return false;
    }
    cars_.emplace(car.car_id, car);
    return true;
}

Car *Registry::find(const string &car_id)
{
    auto found = cars_.find(car_id);
    return found == cars_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &car_id) const
{
    return cars_.count(car_id) != 0;
}

size_t Registry::count() const
{
    return cars_.size();
}

vector<string> Registry::sorted_ids() const
{
    vector<string> ids;
    ids.reserve(cars_.size());
    for (const auto &entry : cars_) {
        ids.push_back(entry.first);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

vector<Car *> Registry::all_cars()
{
    vector<Car *> result;
    for (const string &car_id : sorted_ids()) {
        result.push_back(&cars_.at(car_id));
    }
    return result;
}

size_t Registry::gridded_count() const
{
    size_t total = 0;
    for (const auto &entry : cars_) {
        if (entry.second.gridded) {
            ++total;
        }
    }
    return total;
}

size_t Registry::status_count(CarStatus status) const
{
    size_t total = 0;
    for (const auto &entry : cars_) {
        if (entry.second.status == status) {
            ++total;
        }
    }
    return total;
}

size_t Registry::finished_count() const
{
    return status_count(CarStatus::Finished);
}

vector<Car> Registry::snapshot() const
{
    vector<Car> records;
    for (const string &car_id : sorted_ids()) {
        records.push_back(cars_.at(car_id));
    }
    return records;
}

void Registry::restore(const vector<Car> &records)
{
    cars_.clear();
    for (const Car &car : records) {
        cars_.emplace(car.car_id, car);
    }
}
