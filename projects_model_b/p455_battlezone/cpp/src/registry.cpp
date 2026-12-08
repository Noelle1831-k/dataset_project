#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::reset(i64 size) {
    ready_ = true;
    size_ = size;
    turn_ = 0;
    tanks_.clear();
}

bool Registry::ready() const { return ready_; }

void Registry::add(const Tank &tank) { tanks_[tank.ident] = tank; }

Tank *Registry::get(const string &ident) {
    auto found = tanks_.find(ident);
    return found == tanks_.end() ? nullptr : &found->second;
}

const Tank *Registry::get(const string &ident) const {
    auto found = tanks_.find(ident);
    return found == tanks_.end() ? nullptr : &found->second;
}

vector<const Tank *> Registry::all() const {
    vector<const Tank *> rows;
    for (const auto &entry : tanks_) rows.push_back(&entry.second);
    return rows;
}

vector<const Tank *> Registry::alive() const {
    vector<const Tank *> rows;
    for (const auto &entry : tanks_) {
        if (entry.second.alive) rows.push_back(&entry.second);
    }
    return rows;
}

i64 Registry::count() const { return static_cast<i64>(tanks_.size()); }

RegistryState Registry::snapshot() const { return RegistryState{size_, turn_, tanks_}; }

void Registry::restore(const RegistryState &state) {
    ready_ = true;
    size_ = state.size;
    turn_ = state.turn;
    tanks_ = state.tanks;
}

void Registry::advance() { ++turn_; }
i64 Registry::size() const { return size_; }
i64 Registry::turn() const { return turn_; }
