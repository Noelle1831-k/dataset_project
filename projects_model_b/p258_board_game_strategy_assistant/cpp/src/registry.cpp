#include "common.hpp"

using namespace std;

namespace engine {

Repository::Repository()
    : units_(), theater_(), target_(0), initialized_(false), mutations_(0) {}

void Repository::reset(const string& theater, i64 target) {
    units_.clear();
    theater_ = theater;
    target_ = target;
    initialized_ = true;
    mutations_ = 0;
}

void Repository::add(const Unit& unit) {
    units_[unit.uid] = unit;
    ++mutations_;
}

Unit* Repository::get(const string& uid) {
    auto found = units_.find(uid);
    return found == units_.end() ? nullptr : &found->second;
}

const Unit* Repository::get(const string& uid) const {
    auto found = units_.find(uid);
    return found == units_.end() ? nullptr : &found->second;
}

bool Repository::exists(const string& uid) const {
    return units_.count(uid) != 0;
}

bool Repository::initialized() const {
    return initialized_;
}

i64 Repository::mutations() const {
    return mutations_;
}

void Repository::bumpMutations() {
    ++mutations_;
}

i64 Repository::unitCount() const {
    return static_cast<i64>(units_.size());
}

vector<Unit> Repository::allUnits() const {
    vector<Unit> result;
    result.reserve(units_.size());
    for (const auto& item : units_) {
        result.push_back(item.second);
    }
    return result;
}

vector<Unit> Repository::factionUnits(char faction) const {
    vector<Unit> result;
    for (const auto& item : units_) {
        if (item.second.faction == faction) {
            result.push_back(item.second);
        }
    }
    return result;
}

Snapshot Repository::snapshot() const {
    Snapshot image;
    image.theater = theater_;
    image.target = target_;
    image.initialized = initialized_;
    image.mutations = mutations_;
    image.units = allUnits();
    return image;
}

void Repository::restore(const Snapshot& image) {
    theater_ = image.theater;
    target_ = image.target;
    initialized_ = image.initialized;
    mutations_ = image.mutations;
    units_.clear();
    for (const Unit& unit : image.units) {
        units_[unit.uid] = unit;
    }
}
}
