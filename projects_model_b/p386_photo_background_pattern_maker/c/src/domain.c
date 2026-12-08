#include "common.h"

int dom_style_bonus(const char *style) {
    if (strcmp(style, "dots") == 0) {
        return 12;
    }
    if (strcmp(style, "stripes") == 0) {
        return 25;
    }
    if (strcmp(style, "grid") == 0) {
        return 18;
    }
    if (strcmp(style, "waves") == 0) {
        return 30;
    }
    return 22;
}

int64_t dom_color_luma(const char *color) {
    unsigned int red = 0;
    unsigned int green = 0;
    unsigned int blue = 0;
    sscanf(color, "%2x%2x%2x", &red, &green, &blue);
    return ((int64_t)red * 3 + green * 6 + blue * 10) / 10;
}

int64_t dom_canvas_score(const Canvas *canvas) {
    if (!canvas->has_pattern) {
        return 0;
    }
    const Pattern *pattern = &canvas->pattern;
    int64_t total = (int64_t)canvas->tone * 2 + dom_color_luma(pattern->color) * 2;
    total += (int64_t)pattern->opacity * 5 + pattern->scale * 4;
    total += dom_style_bonus(pattern->style) * 3 + (int64_t)canvas->shape_count * 7;
    return total / 2;
}

const char *dom_pattern_name(const Canvas *canvas) {
    if (!canvas->has_pattern) {
        return "none";
    }
    return canvas->pattern.style;
}

void dom_init_canvas(Canvas *canvas, const char *id, int width, int height, int tone) {
    memset(canvas, 0, sizeof(*canvas));
    strcpy(canvas->id, id);
    canvas->width = width;
    canvas->height = height;
    canvas->tone = tone;
    canvas->has_pattern = false;
    canvas->shape_count = 0;
}
