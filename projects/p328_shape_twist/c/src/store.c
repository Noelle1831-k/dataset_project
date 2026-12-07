#include "app.h"

static const Cell SQUARE_CELLS[4] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
static const Cell TRIANGLE_CELLS[5] = {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {0, 2}};
static const Cell CIRCLE_CELLS[5] = {{1, 0}, {0, 1}, {1, 1}, {2, 1}, {1, 2}};

static void build_mask(Engine *engine, int mask) {
    for (int y = 0; y < engine->height; y++) {
        for (int x = 0; x < engine->width; x++) {
            int index = y * engine->width + x;
            int keep = 0;
            if (mask == 0) {
                keep = 1;
            } else if (mask == 1) {
                keep = (x == 0 || y == 0 || x == engine->width - 1 || y == engine->height - 1);
            } else if (mask == 2) {
                keep = (x == y);
            } else if (mask == 3) {
                keep = (x == 0 || x == engine->width - 1) && (y == 0 || y == engine->height - 1);
            } else if (mask == 4) {
                keep = (x >= engine->width / 2);
            }
            engine->target[index] = keep;
        }
    }
}

Engine *create_engine(int width, int height, int mask) {
    Engine *engine = (Engine *)calloc(1, sizeof(Engine));
    if (engine == NULL) {
        return NULL;
    }
    engine->width = width;
    engine->height = height;
    engine->mask = mask;
    engine->target = (int *)calloc((size_t)width * (size_t)height, sizeof(int));
    engine->occupied = (int *)calloc((size_t)width * (size_t)height, sizeof(int));
    engine->piece_capacity = 16;
    engine->pieces = (Piece *)calloc((size_t)engine->piece_capacity, sizeof(Piece));
    engine->history_capacity = 16;
    engine->history = (HistoryEntry *)calloc((size_t)engine->history_capacity, sizeof(HistoryEntry));
    if (engine->target == NULL || engine->occupied == NULL || engine->pieces == NULL || engine->history == NULL) {
        destroy_engine(engine);
        return NULL;
    }
    build_mask(engine, mask);
    return engine;
}

void destroy_engine(Engine *engine) {
    if (engine == NULL) {
        return;
    }
    free(engine->target);
    free(engine->occupied);
    free(engine->pieces);
    free(engine->history);
    free(engine);
}

int orient_cells(char kind, int rot, int flip, Cell cells[MAX_CELLS]) {
    const Cell *base = SQUARE_CELLS;
    int count = 4;
    if (kind == 'T') {
        base = TRIANGLE_CELLS;
        count = 5;
    } else if (kind == 'C') {
        base = CIRCLE_CELLS;
        count = 5;
    }
    int min_x = 0;
    int min_y = 0;
    for (int i = 0; i < count; i++) {
        int x = (flip == 1) ? -base[i].x : base[i].x;
        int y = base[i].y;
        int step = 0;
        while (step < rot) {
            int rotated_x = y;
            int rotated_y = -x;
            x = rotated_x;
            y = rotated_y;
            step++;
        }
        cells[i].x = x;
        cells[i].y = y;
        if (i == 0 || x < min_x) {
            min_x = x;
        }
        if (i == 0 || y < min_y) {
            min_y = y;
        }
    }
    for (int i = 0; i < count; i++) {
        cells[i].x -= min_x;
        cells[i].y -= min_y;
    }
    for (int i = 1; i < count; i++) {
        Cell key = cells[i];
        int j = i - 1;
        while (j >= 0 && (cells[j].y > key.y || (cells[j].y == key.y && cells[j].x > key.x))) {
            cells[j + 1] = cells[j];
            j--;
        }
        cells[j + 1] = key;
    }
    return count;
}

int in_bounds(const Engine *engine, int x, int y) {
    return x >= 0 && y >= 0 && x < engine->width && y < engine->height;
}

int is_target(const Engine *engine, int x, int y) {
    if (!in_bounds(engine, x, y)) {
        return 0;
    }
    return engine->target[y * engine->width + x];
}

int is_free(const Engine *engine, int x, int y) {
    if (!in_bounds(engine, x, y)) {
        return 0;
    }
    return engine->occupied[y * engine->width + x] == 0;
}

int target_count(const Engine *engine) {
    int total = 0;
    for (int y = 0; y < engine->height; y++) {
        for (int x = 0; x < engine->width; x++) {
            if (engine->target[y * engine->width + x]) {
                total++;
            }
        }
    }
    return total;
}

int covered_count(const Engine *engine) {
    int total = 0;
    for (int y = 0; y < engine->height; y++) {
        for (int x = 0; x < engine->width; x++) {
            if (engine->occupied[y * engine->width + x] != 0) {
                total++;
            }
        }
    }
    return total;
}

int piece_index(Engine *engine, const char *id) {
    for (int i = 0; i < engine->piece_count; i++) {
        if (strcmp(engine->pieces[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

Piece *find_piece(Engine *engine, const char *id) {
    int index = piece_index(engine, id);
    if (index < 0) {
        return NULL;
    }
    return &engine->pieces[index];
}
