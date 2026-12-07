#include "app.h"

Canvas *canvas_new(int width, int height) {
    if (width <= 0 || height <= 0) {
        return NULL;
    }
    if (width > MAX_SIDE || height > MAX_SIDE) {
        return NULL;
    }
    Canvas *canvas = (Canvas *)malloc(sizeof(Canvas));
    if (canvas == NULL) {
        return NULL;
    }
    int total = width * height;
    canvas->cells = (int *)calloc((size_t)total, sizeof(int));
    if (canvas->cells == NULL) {
        free(canvas);
        return NULL;
    }
    canvas->width = width;
    canvas->height = height;
    return canvas;
}

void canvas_free(Canvas *canvas) {
    if (canvas == NULL) {
        return;
    }
    free(canvas->cells);
    canvas->cells = NULL;
    free(canvas);
}

int canvas_index(const Canvas *canvas, int x, int y) {
    return y * canvas->width + x;
}

int canvas_inside(const Canvas *canvas, int x, int y) {
    if (x < 0 || y < 0) {
        return 0;
    }
    return x < canvas->width && y < canvas->height;
}

int canvas_get(const Canvas *canvas, int x, int y) {
    return canvas->cells[canvas_index(canvas, x, y)];
}

void canvas_put(Canvas *canvas, int x, int y, int value) {
    canvas->cells[canvas_index(canvas, x, y)] = value;
}

int canvas_fill_from(Canvas *canvas, const int *cells) {
    if (canvas == NULL || cells == NULL) {
        return 0;
    }
    int total = canvas->width * canvas->height;
    for (int i = 0; i < total; i += 1) {
        canvas->cells[i] = cells[i];
    }
    return 1;
}

void library_init(PatternLibrary *library) {
    library->count = 0;
}

int library_add(PatternLibrary *library, const Pattern *pattern) {
    if (library->count >= MAX_PATTERNS) {
        return 0;
    }
    if (library_find(library, pattern->name) != NULL) {
        return 0;
    }
    library->items[library->count] = *pattern;
    library->count += 1;
    return 1;
}

Pattern *library_find(PatternLibrary *library, const char *name) {
    for (int i = 0; i < library->count; i += 1) {
        if (strcmp(library->items[i].name, name) == 0) {
            return &library->items[i];
        }
    }
    return NULL;
}

int pattern_build(Pattern *out, const char *name, int width, int height, const int *cells) {
    if (!valid_pattern_dims((long long)width, (long long)height)) {
        return 0;
    }
    size_t name_len = strlen(name);
    if (name_len == 0 || name_len > 16) {
        return 0;
    }
    int total = width * height;
    out->cells = (int *)calloc((size_t)total, sizeof(int));
    if (out->cells == NULL) {
        return 0;
    }
    for (int i = 0; i < total; i += 1) {
        out->cells[i] = cells[i];
    }
    memcpy(out->name, name, name_len);
    out->name[name_len] = '\0';
    out->width = width;
    out->height = height;
    return 1;
}

int pattern_cell(const Pattern *pattern, int px, int py) {
    return pattern->cells[py * pattern->width + px];
}

int inside_ll(const Canvas *canvas, long long x, long long y) {
    if (canvas == NULL) {
        return 0;
    }
    if (x < 0 || y < 0) {
        return 0;
    }
    return x < (long long)canvas->width && y < (long long)canvas->height;
}
