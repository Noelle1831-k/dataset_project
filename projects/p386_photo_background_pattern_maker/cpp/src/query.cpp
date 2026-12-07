#include <utility>
#include "app.hpp"

vector<Elem> elems_for_layer(const App &app, int lid) {
    vector<Elem> picked;
    for (size_t i = 0; i < app.elems.size(); i++) {
        if (app.elems[i].layer == lid) {
            picked.push_back(app.elems[i]);
        }
    }
    return picked;
}

bool fits_canvas(const App &app, int x, int y, int w, int h) {
    if (x < 0 || y < 0 || w < 1 || h < 1) {
        return false;
    }
    return x + w <= app.w && y + h <= app.h;
}

int max_elem_width(const App &app) {
    int best = 0;
    for (size_t i = 0; i < app.elems.size(); i++) {
        if (app.elems[i].w > best) {
            best = app.elems[i].w;
        }
    }
    return best;
}

int style_count(const App &app) {
    bool seen[6] = {false, false, false, false, false, false};
    int count = 0;
    for (size_t i = 0; i < app.layers.size(); i++) {
        int code = app.layers[i].style;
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

long long pattern_area(const Layer &layer, int width, int height) {
    if (width <= 0 || height <= 0) {
        return 0;
    }
    return pattern_axis(width, layer.size, layer.repeat) * pattern_axis(height, layer.size, layer.repeat);
}

long long union_area(const vector<Elem> &rects) {
    if (rects.empty()) {
        return 0;
    }
    vector<int> xs;
    for (size_t i = 0; i < rects.size(); i++) {
        xs.push_back(rects[i].x);
        xs.push_back(rects[i].x + rects[i].w);
    }
    sort(xs.begin(), xs.end());
    long long total_area = 0;
    for (size_t i = 0; i + 1 < xs.size(); i++) {
        int x0 = xs[i];
        int x1 = xs[i + 1];
        if (x1 <= x0) {
            continue;
        }
        vector<pair<int, int>> spans;
        for (size_t j = 0; j < rects.size(); j++) {
            if (rects[j].x <= x0 && rects[j].x + rects[j].w >= x1) {
                spans.push_back(make_pair(rects[j].y, rects[j].y + rects[j].h));
            }
        }
        if (spans.empty()) {
            continue;
        }
        sort(spans.begin(), spans.end());
        long long merged = 0;
        int cur0 = spans[0].first;
        int cur1 = spans[0].second;
        for (size_t j = 1; j < spans.size(); j++) {
            int lo = spans[j].first;
            int hi = spans[j].second;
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
