#include "common.h"

static int hex_pair(const char *text) {
    const char pair[3] = { text[0], text[1], '\0' };
    return (int)strtol(pair, NULL, 16);
}

const char *dom_role_name(int index) {
    static const char *const roles[5] = {
        "primary", "accent", "neutral", "background", "text"
    };
    if (index < 0 || index >= 5) {
        return "text";
    }
    return roles[index];
}

int dom_role_bonus(const char *role) {
    if (strcmp(role, "primary") == 0) {
        return 200;
    }
    if (strcmp(role, "accent") == 0) {
        return 150;
    }
    if (strcmp(role, "neutral") == 0) {
        return 100;
    }
    if (strcmp(role, "background") == 0) {
        return 50;
    }
    return 0;
}

bool dom_build(const char *ident, const char *hex_code, const char *role, Color *out) {
    if (strlen(ident) >= sizeof(out->ident) || strlen(role) >= sizeof(out->role)) {
        return false;
    }
    snprintf(out->ident, sizeof(out->ident), "%s", ident);
    snprintf(out->hex_code, sizeof(out->hex_code), "%s", hex_code);
    snprintf(out->role, sizeof(out->role), "%s", role);
    out->red = hex_pair(hex_code + 1);
    out->green = hex_pair(hex_code + 3);
    out->blue = hex_pair(hex_code + 5);
    const int64_t weighted = 2126LL * out->red + 7152LL * out->green + 722LL * out->blue;
    out->lum = (int)(weighted / 255);
    out->score = 10000 - abs(out->lum - 5000) + dom_role_bonus(role);
    return true;
}

void dom_render(const Color *color, char *buffer, size_t size) {
    snprintf(buffer, size,
             "ROW id=%s hex=%s role=%s lum=%d score=%d",
             color->ident, color->hex_code, color->role, color->lum, color->score);
}
