#include "app.hpp"

#include <algorithm>

using namespace std;

const char *MODE_NAMES[3] = {"bus", "train", "taxi"};

int Store::count() const {
    return static_cast<int>(items_.size());
}

bool Store::is_full() const {
    return static_cast<int>(items_.size()) >= MAX_VEHICLES;
}

bool Store::contains(const string &identifier) const {
    for (size_t index = 0; index < items_.size(); index += 1) {
        if (items_[index].id == identifier) {
            return true;
        }
    }
    return false;
}

Vehicle *Store::get(const string &identifier) {
    for (size_t index = 0; index < items_.size(); index += 1) {
        if (items_[index].id == identifier) {
            return &items_[index];
        }
    }
    return nullptr;
}

bool Store::add(const Vehicle &vehicle) {
    if (is_full() || contains(vehicle.id)) {
        return false;
    }
    items_.push_back(vehicle);
    return true;
}

bool Store::replace(const Vehicle &vehicle) {
    for (size_t index = 0; index < items_.size(); index += 1) {
        if (items_[index].id == vehicle.id) {
            items_[index] = vehicle;
            return true;
        }
    }
    return false;
}

bool Store::remove(const string &identifier, Vehicle &out) {
    for (size_t index = 0; index < items_.size(); index += 1) {
        if (items_[index].id == identifier) {
            out = items_[index];
            items_.erase(items_.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

vector<Vehicle> Store::all_items() const {
    return items_;
}

vector<Vehicle> Store::sorted_items() const {
    vector<Vehicle> result = items_;
    sort(result.begin(), result.end(), [](const Vehicle &left, const Vehicle &right) {
        return left.id < right.id;
    });
    return result;
}
