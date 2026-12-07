#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
int wall_key(int x, int y) {
    return x * 64 + y;
}
}

void Registry::reset(int n, int ax, int ay, int bx, int by) {
    active = true;
    size = n;
    sx = ax;
    sy = ay;
    gx = bx;
    gy = by;
    px = ax;
    py = ay;
    ticks = 0;
    steps = 0;
    phase = Run::Running;
    arrows.clear();
    walls.clear();
}

bool Registry::in_bounds(int x, int y) const {
    return valid_cell(size, x, y);
}

Arrow *Registry::arrow_at(int x, int y) {
    for (auto &entry : arrows) {
        if (entry.second.x == x && entry.second.y == y) {
            return &entry.second;
        }
    }
    return nullptr;
}

const Arrow *Registry::arrow_at(int x, int y) const {
    for (const auto &entry : arrows) {
        if (entry.second.x == x && entry.second.y == y) {
            return &entry.second;
        }
    }
    return nullptr;
}

bool Registry::add_arrow(const Arrow &arrow) {
    if (static_cast<int>(arrows.size()) >= MAX_ARROWS) {
        return false;
    }
    arrows[arrow.ident] = arrow;
    return true;
}

bool Registry::remove_arrow(const string &ident) {
    return arrows.erase(ident) > 0;
}

int Registry::arrow_count() const {
    return static_cast<int>(arrows.size());
}

int Registry::wall_count() const {
    return static_cast<int>(walls.size());
}

bool Registry::has_wall(int x, int y) const {
    return walls.find(wall_key(x, y)) != walls.end();
}

bool Registry::toggle_wall(int x, int y) {
    int key = wall_key(x, y);
    auto found = walls.find(key);
    if (found != walls.end()) {
        walls.erase(found);
        return false;
    }
    walls[key] = true;
    return true;
}

Snapshot Registry::snapshot() const {
    Snapshot snap;
    snap.active = active;
    snap.size = size;
    snap.sx = sx;
    snap.sy = sy;
    snap.gx = gx;
    snap.gy = gy;
    snap.px = px;
    snap.py = py;
    snap.ticks = ticks;
    snap.steps = steps;
    snap.phase = phase;
    for (const auto &entry : arrows) {
        snap.arrows.push_back(entry.second);
    }
    for (const auto &entry : walls) {
        snap.walls.push_back(make_pair(entry.first / 64, entry.first % 64));
    }
    return snap;
}

void Registry::restore(const Snapshot &snap) {
    active = snap.active;
    size = snap.size;
    sx = snap.sx;
    sy = snap.sy;
    gx = snap.gx;
    gy = snap.gy;
    px = snap.px;
    py = snap.py;
    ticks = snap.ticks;
    steps = snap.steps;
    phase = snap.phase;
    arrows.clear();
    for (const Arrow &arrow : snap.arrows) {
        arrows[arrow.ident] = arrow;
    }
    walls.clear();
    for (const auto &cell : snap.walls) {
        walls[wall_key(cell.first, cell.second)] = true;
    }
}
