#include "app.hpp"

Palette *Store::get(int pid) {
    for (size_t i = 0; i < palettes.size(); i += 1) {
        if (palettes[i].id == pid) {
            return &palettes[i];
        }
    }
    return nullptr;
}

bool Store::exists(int pid) const {
    for (size_t i = 0; i < palettes.size(); i += 1) {
        if (palettes[i].id == pid) {
            return true;
        }
    }
    return false;
}

Palette *Store::create(int pid, const std::string &name, const std::string &cat) {
    Palette pal;
    pal.id = pid;
    pal.name = name;
    pal.cat = cat;
    palettes.push_back(pal);
    return &palettes.back();
}

std::vector<int> Store::ids() const {
    std::vector<int> keys;
    for (size_t i = 0; i < palettes.size(); i += 1) {
        keys.push_back(palettes[i].id);
    }
    std::sort(keys.begin(), keys.end());
    return keys;
}

int Store::count() const {
    return static_cast<int>(palettes.size());
}

int Store::color_total() const {
    int total = 0;
    for (size_t i = 0; i < palettes.size(); i += 1) {
        total += static_cast<int>(palettes[i].colors.size());
    }
    return total;
}

Store Store::clone() const {
    Store copy;
    copy.palettes = palettes;
    return copy;
}

void Store::restore(const Store &snap) {
    palettes = snap.palettes;
}

bool make_color(const std::string &hex, const std::string &note, Color &out) {
    int r = 0;
    int g = 0;
    int b = 0;
    if (!parse_hex(hex, r, g, b)) {
        return false;
    }
    std::string upper;
    for (size_t i = 0; i < hex.size(); i += 1) {
        char c = hex[i];
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
        upper.push_back(c);
    }
    out.hex = upper;
    out.r = r;
    out.g = g;
    out.b = b;
    out.note = note;
    return true;
}
