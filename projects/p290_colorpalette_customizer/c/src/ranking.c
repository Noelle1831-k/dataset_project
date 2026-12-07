#include "app.h"

int ranked_indices(const Palette *palette, int low, int high, int *indices, int max_indices) {
    int count = filter_range(palette, low, high, indices, max_indices);
    int place = 0;
    while (place < count) {
        int key = indices[place];
        int key_lum = luminance(&palette->colors[key]);
        int scan = place - 1;
        while (scan >= 0) {
            int other = indices[scan];
            int other_lum = luminance(&palette->colors[other]);
            int move = other_lum < key_lum || (other_lum == key_lum && other > key);
            if (!move) {
                break;
            }
            indices[scan + 1] = other;
            scan -= 1;
        }
        indices[scan + 1] = key;
        place += 1;
    }
    return count;
}

void rank_text(const Palette *palette, int requested, int low, int high, char *out, size_t cap) {
    int indices[MAX_COLORS];
    int count = ranked_indices(palette, low, high, indices, MAX_COLORS);
    int limit;
    int place = 0;
    size_t used = 0;
    if (count == 0 || requested == 0) {
        snprintf(out, cap, "RANK NONE");
        return;
    }
    limit = requested < count ? requested : count;
    out[0] = '\0';
    while (place < limit) {
        int index = indices[place];
        const Color *color = &palette->colors[index];
        char hex[8];
        int written;
        format_hex(color->r, color->g, color->b, hex, sizeof(hex));
        if (place == 0) {
            written = snprintf(out + used, cap - used, "RANK %d %d %s %d", place + 1, index, hex, luminance(color));
        } else {
            written = snprintf(out + used, cap - used, "\nRANK %d %d %s %d", place + 1, index, hex, luminance(color));
        }
        if (written < 0) {
            break;
        }
        used += (size_t)written;
        if (used >= cap) {
            break;
        }
        place += 1;
    }
}
