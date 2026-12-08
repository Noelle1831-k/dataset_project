#include "common.hpp"
using namespace std;
using namespace engine;

static const size_t CAPACITY = 512;

bool Registry::add(const Shape& shape) {
    if (items.find(shape.id) != items.end()) return false;
    if (items.size() >= CAPACITY) return false;
    items.emplace(shape.id, shape);
    return true;
}

Shape* Registry::find(i64 id) {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

const Shape* Registry::find(i64 id) const {
    auto it = items.find(id);
    return it == items.end() ? nullptr : &it->second;
}

bool Registry::remove(i64 id) {
    return items.erase(id) > 0;
}

vector<Shape> Registry::allShapes() const {
    vector<Shape> result;
    for (const auto& entry : items) result.push_back(entry.second);
    sort(result.begin(), result.end(), [](const Shape& left, const Shape& right) {
        return left.id < right.id;
    });
    return result;
}

unordered_map<i64, Shape> Registry::snapshot() const {
    unordered_map<i64, Shape> state;
    for (const auto& entry : items) state.emplace(entry.first, cloneShape(entry.second));
    return state;
}

void Registry::restore(const unordered_map<i64, Shape>& state) {
    items.clear();
    for (const auto& entry : state) items.emplace(entry.first, cloneShape(entry.second));
}

vector<i64> Registry::counters() const {
    i64 totalArea = 0;
    i64 totalFill = 0;
    for (const auto& entry : items) {
        totalArea += areaOf(entry.second);
        totalFill += entry.second.fill;
    }
    return {static_cast<i64>(items.size()), totalArea, totalFill};
}
