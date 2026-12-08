#include "common.h"

int dom_effective(int base, int scale) {
    int scaled = (base * scale) / 100;
    return scaled < 1 ? 1 : scaled;
}

int dom_fits(int panel_w, int panel_h, int x, int y, int eff_w, int eff_h) {
    if (x < 0 || y < 0) {
        return 0;
    }
    return x + eff_w <= panel_w && y + eff_h <= panel_h;
}

int dom_known_kind(const char *kind) {
    return strcmp(kind, "PATTERN") == 0 || strcmp(kind, "BORDER") == 0 ||
           strcmp(kind, "FRAME") == 0 || strcmp(kind, "ORNAMENT") == 0;
}

int64_t dom_area_bps(const Placement *placement) {
    int64_t width = (int64_t)placement->width;
    int64_t height = (int64_t)placement->height;
    int64_t scale = (int64_t)placement->scale;
    return width * height * scale * scale;
}

int64_t dom_panel_area(const Panel *panel) {
    return (int64_t)panel->width * (int64_t)panel->height;
}
