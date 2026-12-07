#include "app.h"

typedef struct {
    int lo;
    int hi;
} Span;

static int int_cmp(const void *a, const void *b) {
    int left = *(const int *)a;
    int right = *(const int *)b;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

static int span_cmp(const void *a, const void *b) {
    const Span *left = (const Span *)a;
    const Span *right = (const Span *)b;
    if (left->lo != right->lo) {
        return left->lo < right->lo ? -1 : 1;
    }
    if (left->hi != right->hi) {
        return left->hi < right->hi ? -1 : 1;
    }
    return 0;
}

int elems_for_layer(const App *app, int lid, Elem *out, int cap) {
    int count = 0;
    for (int i = 0; i < app->elem_count; i++) {
        if (app->elems[i].layer == lid && count < cap) {
            out[count] = app->elems[i];
            count++;
        }
    }
    return count;
}

bool fits_canvas(const App *app, int x, int y, int w, int h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        return false;
    }
    return x + w <= app->w && y + h <= app->h;
}

int max_elem_width(const App *app) {
    int best = 0;
    for (int i = 0; i < app->elem_count; i++) {
        if (app->elems[i].w > best) {
            best = app->elems[i].w;
        }
    }
    return best;
}

int style_count(const App *app) {
    bool seen[6] = {false, false, false, false, false, false};
    int count = 0;
    for (int i = 0; i < app->layer_count; i++) {
        int code = app->layers[i].style;
        if (code >= 1 && code <= 5 && !seen[code]) {
            seen[code] = true;
            count++;
        }
    }
    return count;
}

long long pattern_axis(int extent, int size, int gap) {
    long long period = size + gap;
    long long full = extent / period;
    long long rem = extent % period;
    long long covered = full * size;
    if (rem < size) {
        covered += rem;
    } else {
        covered += size;
    }
    return covered;
}

long long pattern_area(const Layer *layer, int width, int height) {
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return pattern_axis(width, layer->size, layer->repeat) * pattern_axis(height, layer->size, layer->repeat);
}

long long union_area(const Elem *rects, int count) {
    if (count <= 0) {
        return 0;
    }
    int xs[2 * MAX_ELEMS];
    for (int i = 0; i < count; i++) {
        xs[i * 2] = rects[i].x;
        xs[i * 2 + 1] = rects[i].x + rects[i].w;
    }
    int xn = count * 2;
    qsort(xs, (size_t)xn, sizeof(int), int_cmp);
    long long total_area = 0;
    for (int i = 0; i + 1 < xn; i++) {
        int x0 = xs[i];
        int x1 = xs[i + 1];
        if (x1 <= x0) {
            continue;
        }
        Span spans[MAX_ELEMS];
        int sc = 0;
        for (int j = 0; j < count; j++) {
            if (rects[j].x <= x0 && rects[j].x + rects[j].w >= x1) {
                spans[sc].lo = rects[j].y;
                spans[sc].hi = rects[j].y + rects[j].h;
                sc++;
            }
        }
        if (sc == 0) {
            continue;
        }
        qsort(spans, (size_t)sc, sizeof(Span), span_cmp);
        long long merged = 0;
        int cur0 = spans[0].lo;
        int cur1 = spans[0].hi;
        for (int j = 1; j < sc; j++) {
            int lo = spans[j].lo;
            int hi = spans[j].hi;
            if (lo > cur1) {
                merged += cur1 - cur0;
                cur0 = lo;
                cur1 = hi;
            } else if (hi > cur1) {
                cur1 = hi;
            }
        }
        merged += cur1 - cur0;
        total_area += (long long)(x1 - x0) * merged;
    }
    return total_area;
}
