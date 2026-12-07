#include "app.h"

static const int DIR_X[4] = {1, -1, 0, 0};
static const int DIR_Y[4] = {0, 0, 1, -1};

int label_components(const Canvas *canvas, int *areas, int *minx, int *miny, int cap) {
    char seen[APP_MAX_CELLS];
    int stack[APP_MAX_CELLS * 2];
    int count = 0;
    int y = 0;
    int x = 0;
    int i = 0;
    for (i = 0; i < APP_MAX_CELLS; i += 1) {
        seen[i] = 0;
    }
    for (y = 0; y < canvas->h; y += 1) {
        for (x = 0; x < canvas->w; x += 1) {
            int seed = 0;
            int area = 0;
            int left = 0;
            int top = 0;
            int sp = 0;
            if (canvas_get(canvas, x, y) != 1) {
                continue;
            }
            seed = canvas_index(canvas, x, y);
            if (seen[seed]) {
                continue;
            }
            area = 0;
            left = x;
            top = y;
            seen[seed] = 1;
            stack[sp] = x;
            sp += 1;
            stack[sp] = y;
            sp += 1;
            while (sp > 0) {
                int cy = 0;
                int cx = 0;
                int d = 0;
                sp -= 1;
                cy = stack[sp];
                sp -= 1;
                cx = stack[sp];
                area += 1;
                if (cx < left) {
                    left = cx;
                }
                if (cy < top) {
                    top = cy;
                }
                for (d = 0; d < 4; d += 1) {
                    int nx = cx + DIR_X[d];
                    int ny = cy + DIR_Y[d];
                    int idx = 0;
                    if (!canvas_inside(canvas, nx, ny)) {
                        continue;
                    }
                    if (canvas_get(canvas, nx, ny) != 1) {
                        continue;
                    }
                    idx = canvas_index(canvas, nx, ny);
                    if (seen[idx]) {
                        continue;
                    }
                    seen[idx] = 1;
                    if (sp + 2 <= (int)(sizeof(stack) / sizeof(stack[0]))) {
                        stack[sp] = nx;
                        sp += 1;
                        stack[sp] = ny;
                        sp += 1;
                    }
                }
            }
            if (count < cap) {
                areas[count] = area;
                minx[count] = left;
                miny[count] = top;
                count += 1;
            }
        }
    }
    return count;
}

int component_before(const int *areas, const int *minx, const int *miny, int a, int b) {
    if (areas[a] != areas[b]) {
        return areas[a] > areas[b];
    }
    if (miny[a] != miny[b]) {
        return miny[a] < miny[b];
    }
    return minx[a] < minx[b];
}

void rank_line(const Canvas *canvas, int depth, char *out, size_t cap) {
    int areas[APP_MAX_CELLS];
    int spans_x[APP_MAX_CELLS];
    int spans_y[APP_MAX_CELLS];
    int order[APP_MAX_CELLS];
    int count = 0;
    int limit = 0;
    int i = 0;
    char piece[48];
    count = label_components(canvas, areas, spans_x, spans_y, APP_MAX_CELLS);
    for (i = 0; i < count; i += 1) {
        order[i] = i;
    }
    for (i = 1; i < count; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && component_before(areas, spans_x, spans_y, key, order[j])) {
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    limit = count < depth ? count : depth;
    out[0] = '\0';
    snprintf(piece, sizeof(piece), "RANK %d", limit);
    text_append(out, cap, piece);
    for (i = 0; i < limit; i += 1) {
        int idx = order[i];
        snprintf(piece, sizeof(piece), " %d:%d,%d", areas[idx], spans_x[idx], spans_y[idx]);
        text_append(out, cap, piece);
    }
}
