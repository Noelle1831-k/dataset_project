#include "app.h"

int blend_target(const char *mode, int current, int value) {
    if (strcmp(mode, "SET") == 0) {
        return value;
    }
    if (strcmp(mode, "ADD") == 0) {
        return clamp_value(current + value);
    }
    if (strcmp(mode, "MUL") == 0) {
        return clamp_value((current * value) / 255);
    }
    return clamp_value(current - value);
}

int do_new(Canvas *canvas, History *history, char **args, int argc, char *out, int cap) {
    int width = 0;
    int height = 0;
    int base = 0;
    if (!int_arg(args, argc, 0, &width) || !int_arg(args, argc, 1, &height) ||
        !int_arg(args, argc, 2, &base)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return 0;
    }
    if (!valid_dim(width) || !valid_dim(height) || !valid_value(base)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return 0;
    }
    history_clear(history);
    canvas_reset(canvas, width, height, base);
    snprintf(out, (size_t)cap, "OK NEW %d %d", width, height);
    return 1;
}

void do_set(Canvas *canvas, History *history, char **args, int argc, char *out, int cap) {
    if (canvas == NULL || canvas->grid == NULL) {
        snprintf(out, (size_t)cap, "ERR NO_CANVAS");
        return;
    }
    if (argc < 3) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    int x = 0;
    int y = 0;
    int value = 0;
    if (!int_arg(args, argc, 0, &x) || !int_arg(args, argc, 1, &y) ||
        !int_arg(args, argc, 2, &value)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_coord(x, canvas->width) || !valid_coord(y, canvas->height)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    if (!valid_value(value)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    history_push(history, canvas);
    canvas_put(canvas, x, y, value);
    snprintf(out, (size_t)cap, "OK SET %d %d", x, y);
}

void do_rect(Canvas *canvas, History *history, char **args, int argc, char *out, int cap) {
    Region region;
    const char *err = NULL;
    int value = 0;
    if (!resolve_region(canvas, args, argc, &region, &err)) {
        snprintf(out, (size_t)cap, "%s", err);
        return;
    }
    if (!int_arg(args, argc, 4, &value)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_value(value)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    history_push(history, canvas);
    int painted = 0;
    for (int y = region.y0; y <= region.y1; y += 1) {
        int row = y * canvas->width;
        for (int x = region.x0; x <= region.x1; x += 1) {
            canvas->grid[row + x] = value;
            painted += 1;
        }
    }
    snprintf(out, (size_t)cap, "OK RECT %d", painted);
}

void do_noise(Canvas *canvas, History *history, char **args, int argc, char *out, int cap) {
    if (canvas == NULL || canvas->grid == NULL) {
        snprintf(out, (size_t)cap, "ERR NO_CANVAS");
        return;
    }
    if (argc < 3) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    int seed = 0;
    int amplitude = 0;
    int cell = 0;
    if (!int_arg(args, argc, 0, &seed) || !int_arg(args, argc, 1, &amplitude) ||
        !int_arg(args, argc, 2, &cell)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!in_range(seed, 0, 1000000000) || !valid_value(amplitude) || !in_range(cell, 1, 32)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    history_push(history, canvas);
    int span = 2 * amplitude + 1;
    int painted = 0;
    for (int y = 0; y < canvas->height; y += 1) {
        int row = y * canvas->width;
        for (int x = 0; x < canvas->width; x += 1) {
            int offset = mix_hash(seed, x, y, cell) % span - amplitude;
            canvas->grid[row + x] = clamp_value(canvas->grid[row + x] + offset);
            painted += 1;
        }
    }
    snprintf(out, (size_t)cap, "OK NOISE %d", painted);
}

void do_blend(Canvas *canvas, History *history, char **args, int argc, char *out, int cap) {
    if (canvas == NULL || canvas->grid == NULL) {
        snprintf(out, (size_t)cap, "ERR NO_CANVAS");
        return;
    }
    if (argc < 7) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    char mode[8];
    upper_copy(args[0], mode, 8);
    if (strcmp(mode, "SET") != 0 && strcmp(mode, "ADD") != 0 &&
        strcmp(mode, "MUL") != 0 && strcmp(mode, "SUB") != 0) {
        snprintf(out, (size_t)cap, "ERR MODE");
        return;
    }
    Region region;
    const char *err = NULL;
    int value = 0;
    int alpha = 0;
    if (!resolve_region(canvas, args + 1, argc - 1, &region, &err)) {
        snprintf(out, (size_t)cap, "%s", err);
        return;
    }
    if (!int_arg(args, argc, 5, &value) || !int_arg(args, argc, 6, &alpha)) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!valid_value(value) || !in_range(alpha, 0, 10000)) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    history_push(history, canvas);
    int painted = 0;
    for (int y = region.y0; y <= region.y1; y += 1) {
        int row = y * canvas->width;
        for (int x = region.x0; x <= region.x1; x += 1) {
            int current = canvas->grid[row + x];
            int target = blend_target(mode, current, value);
            canvas->grid[row + x] = (current * (10000 - alpha) + target * alpha) / 10000;
            painted += 1;
        }
    }
    snprintf(out, (size_t)cap, "OK BLEND %d", painted);
}
