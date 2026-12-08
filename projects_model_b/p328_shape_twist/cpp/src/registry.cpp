#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::clear() {
    shapes.clear();
}

Shape *Registry::find(const string &id) {
    auto entry = shapes.find(id);
    return entry == shapes.end() ? nullptr : &entry->second;
}

const Shape *Registry::find(const string &id) const {
    auto entry = shapes.find(id);
    return entry == shapes.end() ? nullptr : &entry->second;
}

void Registry::add(const Shape &shape) {
    shapes[shape.id] = shape;
}

bool Registry::remove(const string &id) {
    auto entry = shapes.find(id);
    if (entry == shapes.end()) {
        return false;
    }
    shapes.erase(entry);
    return true;
}

int Registry::count() const {
    return static_cast<int>(shapes.size());
}

int Registry::usedCells() const {
    int total = 0;
    for (const auto &entry : shapes) {
        total += entry.second.n;
    }
    return total;
}

bool Registry::collides(const vector<Cell> &cells, const string &ignoreId) const {
    vector<Shape> visible;
    for (const auto &entry : shapes) {
        if (entry.first != ignoreId) {
            visible.push_back(entry.second);
        }
    }
    set<string> occupied = collectCells(visible);
    for (const Cell &cell : cells) {
        if (occupied.find(cellKey(cell.first, cell.second)) != occupied.end()) {
            return true;
        }
    }
    return false;
}

vector<Shape> Registry::sortedShapes() const {
    vector<Shape> values;
    for (const auto &entry : shapes) {
        values.push_back(entry.second);
    }
    return sortShapes(values);
}
