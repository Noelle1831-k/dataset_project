#include "app.h"

void stats_text(const Palette *palette, char *out, size_t cap) {
    long total_r = 0;
    long total_g = 0;
    long total_b = 0;
    long total_lum = 0;
    int unique = 0;
    int indices[MAX_COLORS];
    int best_index;
    char best_hex[8];
    int index;
    if (palette->count == 0) {
        snprintf(out, cap, "STATS 0 0 0 0 0 0 -1 NONE");
        return;
    }
    for (index = 0; index < palette->count; index += 1) {
        const Color *color = &palette->colors[index];
        int prior = 0;
        int duplicate = 0;
        total_r += color->r;
        total_g += color->g;
        total_b += color->b;
        total_lum += luminance(color);
        while (prior < index) {
            const Color *other = &palette->colors[prior];
            if (color->r == other->r && color->g == other->g && color->b == other->b) {
                duplicate = 1;
                break;
            }
            prior += 1;
        }
        if (!duplicate) {
            unique += 1;
        }
    }
    ranked_indices(palette, 0, 255, indices, MAX_COLORS);
    best_index = indices[0];
    format_hex(palette->colors[best_index].r, palette->colors[best_index].g, palette->colors[best_index].b, best_hex, sizeof(best_hex));
    snprintf(out, cap, "STATS %d %ld %ld %ld %ld %d %d %s", palette->count, total_r / palette->count, total_g / palette->count, total_b / palette->count, total_lum / palette->count, unique, best_index, best_hex);
}
