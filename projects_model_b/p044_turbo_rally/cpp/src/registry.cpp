#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Vehicle &car) {
    vehicles_[car.id] = car;
}

Vehicle *Registry::get(const string &id) {
    auto found = vehicles_.find(id);
    return found == vehicles_.end() ? nullptr : &found->second;
}

const Vehicle *Registry::get(const string &id) const {
    auto found = vehicles_.find(id);
    return found == vehicles_.end() ? nullptr : &found->second;
}

void Registry::append_result(const Attempt &row) {
    results_.push_back(row);
}

size_t Registry::count() const {
    return vehicles_.size();
}

size_t Registry::attempt_count(const string &id) const {
    size_t total = 0;
    for (const Attempt &row : results_) {
        if (row.id == id) {
            ++total;
        }
    }
    return total;
}

size_t Registry::attempt_count() const {
    return results_.size();
}

size_t Registry::status_count(const string &id, const string &status) const {
    size_t total = 0;
    for (const Attempt &row : results_) {
        if (row.id == id && row.status == status) {
            ++total;
        }
    }
    return total;
}

size_t Registry::class_count(const string &klass) const {
    size_t total = 0;
    for (const auto &entry : vehicles_) {
        if (entry.second.klass == klass) {
            ++total;
        }
    }
    return total;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    state.vehicles = vehicles_;
    state.results = results_;
    return state;
}

void Registry::restore(const RegistryState &state) {
    vehicles_ = state.vehicles;
    results_ = state.results;
}

const vector<Attempt> &Registry::results() const {
    return results_;
}

vector<Attempt> &Registry::results() {
    return results_;
}
