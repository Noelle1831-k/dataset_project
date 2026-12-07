#include "common.hpp"

namespace engine {

void Registry::add(const Route &route) {
    if (items_.find(route.id) != items_.end()) {
        fail("DUPLICATE");
    }
    items_[route.id] = route;
    order_.push_back(route.id);
}

bool Registry::has(const std::string &id) const {
    return items_.find(id) != items_.end();
}

const Route &Registry::get(const std::string &id) const {
    auto it = items_.find(id);
    if (it == items_.end()) {
        fail("NOT_FOUND");
    }
    return it->second;
}

void Registry::replace(const Route &route) {
    auto it = items_.find(route.id);
    if (it == items_.end()) {
        fail("NOT_FOUND");
    }
    it->second = route;
}

void Registry::remove(const std::string &id) {
    get(id);
    items_.erase(id);
    auto it = std::find(order_.begin(), order_.end(), id);
    if (it != order_.end()) {
        order_.erase(it);
    }
}

std::size_t Registry::size() const {
    return order_.size();
}

std::vector<Route> Registry::all() const {
    std::vector<Route> routes;
    routes.reserve(order_.size());
    for (const std::string &id : order_) {
        routes.push_back(items_.at(id));
    }
    return routes;
}

std::vector<Route> Registry::snapshot() const {
    return all();
}

void Registry::load(const std::vector<Route> &snap) {
    items_.clear();
    order_.clear();
    for (const Route &route : snap) {
        items_[route.id] = route;
        order_.push_back(route.id);
    }
}

std::array<i64, MODE_COUNT> Registry::mode_counts() const {
    std::array<i64, MODE_COUNT> counts{};
    counts.fill(0);
    for (const std::string &id : order_) {
        const Route &route = items_.at(id);
        counts[static_cast<int>(route.mode)] += 1;
    }
    return counts;
}

}  // namespace engine
