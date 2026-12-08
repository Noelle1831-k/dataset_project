#include "common.hpp"

using namespace std;
using namespace engine;

void engine::reg_reset(Registry &reg, i64 cash, int plots, int pens) {
    reg.tick = 0;
    reg.cash = cash;
    reg.plotCount = plots;
    reg.penCount = pens;
    reg.plots.clear();
    reg.pens.clear();
    reg.inventory.clear();
    for (int index = 1; index <= plots; index += 1) {
        Plot plot;
        plot.id = index;
        reg.plots.push_back(plot);
    }
    for (int index = 1; index <= pens; index += 1) {
        Pen pen;
        pen.id = index;
        reg.pens.push_back(pen);
    }
}

Status engine::reg_plot(Registry &reg, int id, Plot *&out) {
    out = nullptr;
    if (id < 1 || id > reg.plotCount) {
        return Status::NotFound;
    }
    out = &reg.plots[static_cast<size_t>(id - 1)];
    return Status::Ok;
}

Status engine::reg_pen(Registry &reg, int id, Pen *&out) {
    out = nullptr;
    if (id < 1 || id > reg.penCount) {
        return Status::NotFound;
    }
    out = &reg.pens[static_cast<size_t>(id - 1)];
    return Status::Ok;
}

void engine::reg_add(Registry &reg, const string &item, i64 qty) {
    reg.inventory[item] += qty;
}

bool engine::reg_take(Registry &reg, const string &item, i64 qty) {
    auto it = reg.inventory.find(item);
    if (it == reg.inventory.end() || it->second < qty) {
        return false;
    }
    it->second -= qty;
    if (it->second == 0) {
        reg.inventory.erase(it);
    }
    return true;
}

i64 engine::reg_stock(const Registry &reg, const string &item) {
    auto it = reg.inventory.find(item);
    return it == reg.inventory.end() ? 0 : it->second;
}

int engine::reg_planted(const Registry &reg) {
    int count = 0;
    for (const Plot &plot : reg.plots) {
        if (!plot.crop.empty()) {
            count += 1;
        }
    }
    return count;
}

int engine::reg_stocked(const Registry &reg) {
    int count = 0;
    for (const Pen &pen : reg.pens) {
        if (!pen.animal.empty()) {
            count += 1;
        }
    }
    return count;
}

i64 engine::reg_producedTotal(const Registry &reg) {
    i64 total = 0;
    for (const Pen &pen : reg.pens) {
        total += pen.produced;
    }
    return total;
}

i64 engine::reg_starvedTotal(const Registry &reg) {
    i64 total = 0;
    for (const Pen &pen : reg.pens) {
        total += pen.starved;
    }
    return total;
}

i64 engine::reg_inventoryValue(const Registry &reg) {
    i64 total = 0;
    for (const auto &entry : reg.inventory) {
        total += entry.second * dom_price(entry.first, reg.tick);
    }
    return total;
}

Snapshot engine::reg_snapshot(const Registry &reg) {
    Snapshot snap;
    snap.tick = reg.tick;
    snap.cash = reg.cash;
    snap.plotCount = reg.plotCount;
    snap.penCount = reg.penCount;
    snap.plots = reg.plots;
    snap.pens = reg.pens;
    snap.inventory = reg.inventory;
    return snap;
}

void engine::reg_restore(Registry &reg, const Snapshot &snap) {
    reg.tick = snap.tick;
    reg.cash = snap.cash;
    reg.plotCount = snap.plotCount;
    reg.penCount = snap.penCount;
    reg.plots = snap.plots;
    reg.pens = snap.pens;
    reg.inventory = snap.inventory;
}
