#include "app.h"

Palette *find_palette(Store *store, const char *id) {
    int index = 0;
    while (index < store->count) {
        if (strcmp(store->palettes[index].id, id) == 0) {
            return &store->palettes[index];
        }
        index += 1;
    }
    return NULL;
}

int palette_count(Store *store) {
    return store->count;
}

void create_palette(Store *store, const char *id, const char *name) {
    Palette *palette = &store->palettes[store->count];
    snprintf(palette->id, sizeof(palette->id), "%s", id);
    snprintf(palette->name, sizeof(palette->name), "%s", name);
    palette->count = 0;
    store->count += 1;
}

int append_color(Palette *palette, Color color) {
    if (palette->count >= MAX_COLORS) {
        return -1;
    }
    palette->colors[palette->count] = color;
    palette->count += 1;
    return palette->count - 1;
}
