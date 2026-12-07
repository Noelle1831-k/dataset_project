#include "app.hpp"

#include <map>

using namespace std;

bool toInt(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (index >= text.size()) {
        return false;
    }
    long long total = 0;
    while (index < text.size()) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    value = static_cast<int>(total) * sign;
    return true;
}

bool bounded(const string &text, int low, int high, int &value) {
    int parsed = 0;
    if (!toInt(text, parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool parseRole(const string &text, string &role) {
    if (text == "COWBOY" || text == "OUTLAW" || text == "CIVILIAN") {
        role = text;
        return true;
    }
    return false;
}

bool parseMode(const string &text, string &mode) {
    if (text == "DUEL" || text == "RAID") {
        mode = text;
        return true;
    }
    return false;
}

static const map<string, WeaponSpec> WEAPONS = {
    {"REVOLVER", {1, 16, 30, 1, 12, 6}},
    {"SHOTGUN", {2, 26, 20, 1, 8, 3}},
    {"RIFLE", {1, 20, 42, 4, 20, 10}},
};

bool parseWeapon(const string &text, string &weapon) {
    if (WEAPONS.find(text) == WEAPONS.end()) {
        return false;
    }
    weapon = text;
    return true;
}

WeaponSpec weaponStats(const string &name) {
    return WEAPONS.at(name);
}
