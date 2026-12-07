#include "app.hpp"

static const int COST_TABLE[3][3] = {
    {150, 250, 350},
    {120, 220, 320},
    {100, 180, 260},
};

int parse_int(const std::string &text, int *out)
{
    if (text.empty()) {
        return 0;
    }
    std::size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= text.size()) {
        return 0;
    }
    long long value = 0;
    for (std::size_t i = start; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return 0;
        }
    }
    *out = (int) (negative ? -value : value);
    return 1;
}

bool parse_id(const std::string &text, std::string *out)
{
    if (text.size() < 1 || text.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool known = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        known = known || (ch >= '0' && ch <= '9') || ch == '_';
        if (!known) {
            return false;
        }
    }
    *out = text;
    return true;
}

bool weapon_lookup(const std::string &name, Weapon *out)
{
    if (name == "pistol") {
        out->cost = 1;
        out->base = 18;
        return true;
    }
    if (name == "smg") {
        out->cost = 3;
        out->base = 34;
        return true;
    }
    if (name == "cannon") {
        out->cost = 6;
        out->base = 70;
        return true;
    }
    return false;
}

int ability_index(const std::string &name)
{
    if (name == "power") {
        return 0;
    }
    if (name == "armor") {
        return 1;
    }
    if (name == "ammo") {
        return 2;
    }
    return -1;
}

int upgrade_cost(int ability, int rank)
{
    return COST_TABLE[ability][rank];
}
