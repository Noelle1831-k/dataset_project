#include "common.hpp"

namespace engine {

bool Registry::add(const Challenge &challenge) {
    if (items_.find(challenge.cid) != items_.end()) return false;
    items_.emplace(challenge.cid, challenge);
    order_.push_back(challenge.cid);
    return true;
}

Challenge *Registry::get(const std::string &cid) {
    auto found = items_.find(cid);
    return found == items_.end() ? nullptr : &found->second;
}

const Challenge *Registry::get(const std::string &cid) const {
    auto found = items_.find(cid);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const std::string &cid) const {
    return items_.find(cid) != items_.end();
}

std::vector<Challenge> Registry::all() const {
    std::vector<Challenge> result;
    result.reserve(order_.size());
    for (const std::string &cid : order_) result.push_back(items_.at(cid));
    return result;
}

int Registry::total() const {
    return static_cast<int>(order_.size());
}

int Registry::count_status(const std::string &status) const {
    int total = 0;
    for (const std::string &cid : order_) {
        if (items_.at(cid).status == status) ++total;
    }
    return total;
}

}  // namespace engine
