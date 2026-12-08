#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() = default;

int Registry::take_seq() {
    int seq = next_seq_;
    next_seq_ += 1;
    return seq;
}

bool Registry::add(const Entity &entity) {
    if (by_id_.find(entity.ident) != by_id_.end()) {
        return false;
    }
    by_id_[entity.ident] = entity;
    order_.push_back(entity.ident);
    return true;
}

void Registry::put(const Entity &entity) {
    if (by_id_.find(entity.ident) == by_id_.end()) {
        order_.push_back(entity.ident);
    }
    by_id_[entity.ident] = entity;
}

bool Registry::remove(const string &ident) {
    auto found = by_id_.find(ident);
    if (found == by_id_.end()) {
        return false;
    }
    by_id_.erase(found);
    order_.erase(std::remove(order_.begin(), order_.end(), ident),
                 order_.end());
    return true;
}

const Entity *Registry::get(const string &ident) const {
    auto found = by_id_.find(ident);
    if (found == by_id_.end()) {
        return nullptr;
    }
    return &found->second;
}

vector<Entity> Registry::all_entities() const {
    vector<Entity> result;
    result.reserve(order_.size());
    for (const string &ident : order_) {
        auto found = by_id_.find(ident);
        if (found != by_id_.end()) {
            result.push_back(found->second);
        }
    }
    return result;
}

size_t Registry::count_status(const string &status) const {
    size_t total = 0;
    for (const auto &entry : by_id_) {
        if (entry.second.status == status) {
            total += 1;
        }
    }
    return total;
}
