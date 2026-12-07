#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Sample &sample) {
    if (items_.find(sample.ident) != items_.end()) {
        return false;
    }
    items_[sample.ident] = sample;
    return true;
}

bool Registry::update(const Sample &sample) {
    auto found = items_.find(sample.ident);
    if (found == items_.end()) {
        return false;
    }
    found->second = sample;
    return true;
}

bool Registry::remove(const string &ident) {
    auto found = items_.find(ident);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    return true;
}

const Sample *Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

int Registry::count() const {
    return static_cast<int>(items_.size());
}

vector<Sample> Registry::all_samples() const {
    vector<Sample> result;
    result.reserve(items_.size());
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

map<string, Sample> Registry::snapshot() const {
    return items_;
}

void Registry::restore(const map<string, Sample> &saved) {
    items_ = saved;
}
