#include "app.hpp"

Palette *find_palette(Store &store, const std::string &id) {
    for (std::size_t index = 0; index < store.palettes.size(); index += 1) {
        if (store.palettes[index].id == id) {
            return &store.palettes[index];
        }
    }
    return nullptr;
}

void create_palette(Store &store, const std::string &id, const std::string &name) {
    Palette palette;
    palette.id = id;
    palette.name = name;
    store.palettes.push_back(palette);
}

int append_color(Palette &palette, const Color &color) {
    if (static_cast<int>(palette.colors.size()) >= MAX_COLORS) {
        return -1;
    }
    palette.colors.push_back(color);
    return static_cast<int>(palette.colors.size()) - 1;
}
