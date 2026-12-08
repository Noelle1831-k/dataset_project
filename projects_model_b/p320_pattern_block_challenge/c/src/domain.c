#include "common.h"

static void normalize(Shape *shape) {
    int min_row = shape->items[0].row;
    int min_col = shape->items[0].col;
    int i;
    for (i = 1; i < shape->count; i++) {
        if (shape->items[i].row < min_row) min_row = shape->items[i].row;
        if (shape->items[i].col < min_col) min_col = shape->items[i].col;
    }
    for (i = 0; i < shape->count; i++) {
        shape->items[i].row -= min_row;
        shape->items[i].col -= min_col;
    }
}

bool dom_kind_valid(const char *kind) {
    return strcmp(kind, "tri") == 0 || strcmp(kind, "rhom") == 0 ||
           strcmp(kind, "trap") == 0 || strcmp(kind, "hex") == 0;
}

int dom_kind_area(const char *kind) {
    if (strcmp(kind, "tri") == 0) return 1;
    if (strcmp(kind, "rhom") == 0) return 2;
    if (strcmp(kind, "trap") == 0) return 3;
    return 6;
}

int dom_level_rows(int level) { return 4 + (level - 1) / 3; }
int dom_level_cols(int level) { return 4 + (level - 1) % 3; }

void dom_rotate(const char *kind, int rot, Shape *shape) {
    Shape base;
    int step;
    base.count = 0;
    if (strcmp(kind, "tri") == 0) {
        base.items[base.count++] = (Cell){0, 0};
    } else if (strcmp(kind, "rhom") == 0) {
        base.items[base.count++] = (Cell){0, 0};
        base.items[base.count++] = (Cell){0, 1};
    } else if (strcmp(kind, "trap") == 0) {
        base.items[base.count++] = (Cell){0, 0};
        base.items[base.count++] = (Cell){0, 1};
        base.items[base.count++] = (Cell){1, 0};
    } else {
        int r;
        for (r = 0; r < 2; r++) {
            int c;
            for (c = 0; c < 3; c++) base.items[base.count++] = (Cell){r, c};
        }
    }
    *shape = base;
    for (step = 0; step < rot; step++) {
        int max_row = shape->items[0].row;
        Shape turned;
        int i;
        turned.count = shape->count;
        for (i = 1; i < shape->count; i++) {
            if (shape->items[i].row > max_row) max_row = shape->items[i].row;
        }
        for (i = 0; i < shape->count; i++) {
            turned.items[i].row = shape->items[i].col;
            turned.items[i].col = max_row - shape->items[i].row;
        }
        *shape = turned;
        normalize(shape);
    }
}

void dom_footprint(const char *kind, int rot, int row, int col, Shape *shape) {
    int i;
    dom_rotate(kind, rot, shape);
    for (i = 0; i < shape->count; i++) {
        shape->items[i].row += row;
        shape->items[i].col += col;
    }
}

bool dom_fit(const Shape *shape, int rows, int cols) {
    int i;
    for (i = 0; i < shape->count; i++) {
        if (shape->items[i].row < 0 || shape->items[i].row >= rows) return false;
        if (shape->items[i].col < 0 || shape->items[i].col >= cols) return false;
    }
    return true;
}

Block dom_make_block(int id, const char *kind, int rot, int row, int col, const char *status) {
    Block block;
    block.id = id;
    strncpy(block.kind, kind, sizeof(block.kind) - 1);
    block.kind[sizeof(block.kind) - 1] = '\0';
    block.rot = rot;
    block.row = row;
    block.col = col;
    strncpy(block.status, status, sizeof(block.status) - 1);
    block.status[sizeof(block.status) - 1] = '\0';
    block.area = dom_kind_area(kind);
    return block;
}

void dom_first_empty(int rows, int cols, const Registry *registry, int *row, int *col) {
    int r, c;
    *row = -1;
    *col = -1;
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (!reg_occupied(registry, r, c, -1)) {
                *row = r;
                *col = c;
                return;
            }
        }
    }
}
