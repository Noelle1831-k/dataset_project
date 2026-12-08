#include "common.hpp"

using namespace std;

namespace engine {

size_t Registry::size() const {
    return order_.size();
}

bool Registry::has(const string &kid) const {
    return by_id_.find(kid) != by_id_.end();
}

void Registry::add(const Kingdom &kingdom) {
    if (has(kingdom.kid)) {
        throw EngineError("DUP");
    }
    by_id_[kingdom.kid] = kingdom;
    order_.push_back(kingdom.kid);
}

Kingdom *Registry::get(const string &kid) {
    auto found = by_id_.find(kid);
    return found == by_id_.end() ? nullptr : &found->second;
}

const Kingdom *Registry::get(const string &kid) const {
    auto found = by_id_.find(kid);
    return found == by_id_.end() ? nullptr : &found->second;
}

bool Registry::remove(const string &kid) {
    auto found = by_id_.find(kid);
    if (found == by_id_.end()) {
        return false;
    }
    by_id_.erase(found);
    order_.erase(std::remove(order_.begin(), order_.end(), kid), order_.end());
    return true;
}

void Registry::restore(const string &kid, const Kingdom &kingdom) {
    bool existed = has(kid);
    by_id_[kid] = kingdom;
    if (!existed) {
        order_.push_back(kid);
    }
}

vector<Kingdom *> Registry::all() {
    vector<Kingdom *> kingdoms;
    for (const string &kid : order_) {
        auto found = by_id_.find(kid);
        if (found != by_id_.end()) {
            kingdoms.push_back(&found->second);
        }
    }
    return kingdoms;
}

Totals Registry::totals() const {
    Totals sums;
    for (const string &kid : order_) {
        auto found = by_id_.find(kid);
        if (found == by_id_.end()) {
            continue;
        }
        sums.gold += found->second.gold;
        sums.grain += found->second.grain;
        sums.troops += found->second.troops;
    }
    return sums;
}

}  // namespace engine
