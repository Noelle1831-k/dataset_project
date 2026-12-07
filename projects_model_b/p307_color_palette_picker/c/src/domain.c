#include "common.h"

static int64_t hex_channel(const char *hex, size_t offset) {
    int64_t value = 0;
    for (size_t i = 0; i < 2; i++) {
        char ch = hex[offset + i];
        int digit;
        if (ch >= '0' && ch <= '9') {
            digit = ch - '0';
        } else if (ch >= 'A' && ch <= 'F') {
            digit = ch - 'A' + 10;
        } else {
            digit = ch - 'a' + 10;
        }
        value = value * 16 + digit;
    }
    return value;
}

bool dom_build_color(const char *hex, int64_t weight, Color *out) {
    memcpy(out->hex, hex, 7);
    out->weight = weight;
    out->r = hex_channel(hex, 0);
    out->g = hex_channel(hex, 2);
    out->b = hex_channel(hex, 4);
    out->lum = (out->r * 299 + out->g * 587 + out->b * 114) / 1000;
    out->bucket = (out->r * 3 + out->g * 5 + out->b * 7) % 16;
    snprintf(out->complement, sizeof(out->complement), "%02X%02X%02X",
             (int)(255 - out->r), (int)(255 - out->g), (int)(255 - out->b));
    return true;
}

bool dom_weight_in_range(int64_t weight) {
    return weight >= MIN_WEIGHT && weight <= MAX_WEIGHT;
}

void dom_color_label(const Color *color, char *buffer, size_t cap) {
    snprintf(buffer, cap, "%s:%" PRId64, color->hex, color->weight);
}

void dom_color_triplet(const Color *color, char *buffer, size_t cap) {
    snprintf(buffer, cap, "%s:%" PRId64 ":%s", color->hex, color->weight,
             color->complement);
}
