#include "common.hpp"

namespace engine {
using namespace std;

int reg_count(const Registry &reg) {
    return static_cast<int>(reg.items.size());
}

bool reg_has(const Registry &reg, const string &ident) {
    return reg.items.count(ident) != 0;
}

void reg_add(Registry &reg, const Color &color) {
    if (reg_has(reg, color.ident)) {
        throw Fault{"DUPLICATE"};
    }
    reg.items[color.ident] = color;
}

Color reg_get(const Registry &reg, const string &ident) {
    const auto found = reg.items.find(ident);
    if (found == reg.items.end()) {
        throw Fault{"NOT_FOUND"};
    }
    return found->second;
}

void reg_update(Registry &reg, const Color &color) {
    if (!reg_has(reg, color.ident)) {
        throw Fault{"NOT_FOUND"};
    }
    reg.items[color.ident] = color;
}

Color reg_remove(Registry &reg, const string &ident) {
    const auto found = reg.items.find(ident);
    if (found == reg.items.end()) {
        throw Fault{"NOT_FOUND"};
    }
    const Color removed = found->second;
    reg.items.erase(found);
    return removed;
}

vector<Color> reg_values(const Registry &reg) {
    vector<Color> values;
    values.reserve(reg.items.size());
    for (const auto &entry : reg.items) {
        values.push_back(entry.second);
    }
    return values;
}

map<string, Color> reg_snapshot(const Registry &reg) {
    return reg.items;
}

void reg_restore(Registry &reg, const map<string, Color> &state) {
    reg.items = state;
}

}  // namespace engine
