#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::Registry::add(const Shape &shape) {
    if (items_.size() >= 256 || items_.count(shape.ident) != 0) {
        return false;
    }
    items_.emplace(shape.ident, shape);
    return true;
}

bool engine::registryCanRegister(const Registry &registry, const string &ident) {
    return registry.count() < 256 && registry.get(ident) == nullptr;
}

Shape *engine::Registry::get(const string &ident) {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

const Shape *engine::Registry::get(const string &ident) const {
    auto found = items_.find(ident);
    return found == items_.end() ? nullptr : &found->second;
}

bool engine::Registry::remove(const string &ident) {
    return items_.erase(ident) != 0;
}

size_t engine::Registry::count() const {
    return items_.size();
}

vector<Shape> engine::Registry::ordered() const {
    vector<Shape> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    return rows;
}

ShapeMap engine::Registry::snapshot() const {
    return items_;
}

void engine::Registry::restore(const ShapeMap &snapshot) {
    items_ = snapshot;
}

array<size_t, 3> engine::Registry::typeCounts() const {
    array<size_t, 3> counts = {0, 0, 0};
    for (const auto &entry : items_) {
        if (entry.second.kind == Kind::Rect) {
            ++counts[0];
        } else if (entry.second.kind == Kind::Circle) {
            ++counts[1];
        } else {
            ++counts[2];
        }
    }
    return counts;
}
