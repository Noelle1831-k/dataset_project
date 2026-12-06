#include "app.hpp"

#include <algorithm>

using namespace std;

string load_image(Store &store, const string &ident, int w, int h, int seed) {
    if (!valid_id(ident)) {
        return "ERR BAD_ID";
    }
    if (w < 1 || h < 1 || w > MAX_DIM || h > MAX_DIM || w * h > MAX_PIXELS) {
        return "ERR SIZE";
    }
    if (seed < 0 || seed > 1000000000) {
        return "ERR SEED";
    }
    string problem = store.create(ident, w, h, seed);
    if (!problem.empty()) {
        return "ERR " + problem;
    }
    return "OK " + ident + " " + to_string(w) + " " + to_string(h);
}

string set_pixel(Store &store, const string &ident, int x, int y, int value) {
    Image *image = store.get(ident);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    if (x < 0 || x >= image->w || y < 0 || y >= image->h) {
        return "ERR RANGE";
    }
    if (value < 0 || value > 255) {
        return "ERR VALUE";
    }
    if (static_cast<int>(image->history.size()) >= MAX_HISTORY) {
        return "ERR HISTORY";
    }
    int index = image->index(x, y);
    int old = image->pixels[index];
    push_snapshot(*image);
    image->pixels[index] = value;
    return "OK " + ident + " " + to_string(x) + " " + to_string(y)
        + " " + to_string(old) + " " + to_string(value);
}

vector<long long> build_integral(const vector<int> &pixels, int w, int h) {
    int stride = w + 1;
    vector<long long> prefix(static_cast<size_t>(stride) * (h + 1), 0);
    for (int y = 1; y <= h; y += 1) {
        long long row_total = 0;
        for (int x = 1; x <= w; x += 1) {
            row_total += pixels[(y - 1) * w + (x - 1)];
            prefix[y * stride + x] = prefix[(y - 1) * stride + x] + row_total;
        }
    }
    return prefix;
}

long long square_sum(const vector<long long> &prefix, int stride, int x0, int y0, int x1, int y1) {
    return prefix[(y1 + 1) * stride + (x1 + 1)]
        - prefix[y0 * stride + (x1 + 1)]
        - prefix[(y1 + 1) * stride + x0]
        + prefix[y0 * stride + x0];
}

string enhance_image(Store &store, const string &ident, int radius, int strength) {
    Image *image = store.get(ident);
    if (image == nullptr) {
        return "ERR NO_IMAGE";
    }
    if (radius < 1 || radius > 3) {
        return "ERR RADIUS";
    }
    if (strength < 0 || strength > 400) {
        return "ERR STRENGTH";
    }
    if (strength > 0 && static_cast<int>(image->history.size()) >= MAX_HISTORY) {
        return "ERR HISTORY";
    }
    const vector<int> &pixels = image->pixels;
    int width = image->w;
    int height = image->h;
    vector<long long> prefix = build_integral(pixels, width, height);
    int stride = width + 1;
    vector<int> enhanced;
    enhanced.reserve(pixels.size());
    int changed = 0;
    long long total_sum = 0;
    for (int y = 0; y < height; y += 1) {
        for (int x = 0; x < width; x += 1) {
            int x0 = max(0, x - radius);
            int y0 = max(0, y - radius);
            int x1 = min(width - 1, x + radius);
            int y1 = min(height - 1, y + radius);
            int count = (x1 - x0 + 1) * (y1 - y0 + 1);
            long long total = square_sum(prefix, stride, x0, y0, x1, y1);
            int average = static_cast<int>(total / count);
            int old = pixels[y * width + x];
            int delta = old - average;
            int adjust = 0;
            if (delta >= 0) {
                adjust = (delta * strength) / 100;
            } else {
                adjust = -(((-delta) * strength) / 100);
            }
            int value = old + adjust;
            if (value < 0) {
                value = 0;
            } else if (value > 255) {
                value = 255;
            }
            if (value != old) {
                changed += 1;
            }
            enhanced.push_back(value);
            total_sum += value;
        }
    }
    if (strength > 0) {
        push_snapshot(*image);
    }
    image->pixels = enhanced;
    return "OK " + ident + " " + to_string(changed) + " " + to_string(total_sum);
}
