#include "common.h"

bool dom_is_kind(char kind) {
    return kind == 'S' || kind == 'T' || kind == 'C';
}

StatusCode dom_parse_mask(const char *text, int rows, int cols,
                          int mask[MAX_ROWS][MAX_COLS], int *target) {
    const char *cursor = text;
    int total = 0;
    for (int y = 0; y < rows; y++) {
        const char *slash = strchr(cursor, '/');
        size_t length = slash == NULL ? strlen(cursor) : (size_t)(slash - cursor);
        if ((int)length != cols) {
            return ST_BAD_ARG;
        }
        for (int x = 0; x < cols; x++) {
            if (cursor[x] != '0' && cursor[x] != '1') {
                return ST_BAD_ARG;
            }
            mask[y][x] = cursor[x] == '1' ? 1 : 0;
            total += mask[y][x];
        }
        if (y < rows - 1) {
            if (slash == NULL) {
                return ST_BAD_ARG;
            }
            cursor = slash + 1;
        } else if (slash != NULL) {
            return ST_BAD_ARG;
        }
    }
    if (cursor[cols] != '\0') {
        return ST_BAD_ARG;
    }
    if (total == 0) {
        return ST_BAD_ARG;
    }
    *target = total;
    return ST_OK;
}

int dom_shape_cells(char kind, int rot, int flip, int x, int y,
                    int cells[MAX_CELLS][2]) {
    static const int square[4][2] = {{0, 0}, {1, 0}, {0, 1}, {1, 1}};
    static const int triangle[3][2] = {{0, 0}, {1, 0}, {0, 1}};
    static const int circle[5][2] = {{0, 1}, {1, 0}, {1, 1}, {1, 2}, {2, 1}};
    const int (*base)[2] = NULL;
    int count = 0;
    int box = 2;
    if (kind == 'S') {
        base = square;
        count = 4;
    } else if (kind == 'T') {
        base = triangle;
        count = 3;
    } else if (kind == 'C') {
        base = circle;
        count = 5;
        box = 3;
    } else {
        return 0;
    }
    for (int index = 0; index < count; index++) {
        int cx = flip ? box - 1 - base[index][0] : base[index][0];
        int cy = base[index][1];
        for (int turn = 0; turn < rot; turn++) {
            int nx = box - 1 - cy;
            int ny = cx;
            cx = nx;
            cy = ny;
        }
        cells[index][0] = x + cx;
        cells[index][1] = y + cy;
    }
    return count;
}

bool dom_cells_in_bounds(const int cells[][2], int n, int rows, int cols) {
    for (int index = 0; index < n; index++) {
        if (cells[index][0] < 0 || cells[index][1] < 0 ||
            cells[index][0] >= cols || cells[index][1] >= rows) {
            return false;
        }
    }
    return true;
}
