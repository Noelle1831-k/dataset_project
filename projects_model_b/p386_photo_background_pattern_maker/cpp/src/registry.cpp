#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Canvas &canvas) {
    if (items_.find(canvas.id) != items_.end()) {
        return false;
    }
    items_.emplace(canvas.id, canvas);
    order_.push_back(canvas.id);
    return true;
}

Canvas *Registry::get(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Canvas *Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

vector<Canvas> Registry::all() const {
    vector<Canvas> canvases;
    canvases.reserve(order_.size());
    for (const string &id : order_) {
        auto found = items_.find(id);
        if (found != items_.end()) {
            canvases.push_back(found->second);
        }
    }
    return canvases;
}

int Registry::count() const {
    return static_cast<int>(order_.size());
}

int Registry::patternedCount() const {
    int total = 0;
    for (const string &id : order_) {
        auto found = items_.find(id);
        if (found != items_.end() && found->second.pattern.has_value()) {
            ++total;
        }
    }
    return total;
}

RegistryState Registry::snapshot() const {
    RegistryState state;
    state.order = order_;
    state.items = items_;
    return state;
}

void Registry::restore(const RegistryState &state) {
    order_ = state.order;
    items_ = state.items;
}
