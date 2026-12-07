#include "app.hpp"

#include <algorithm>

int idiv(int num, int den) {
    int sign = 1;
    int work = num;
    if (work < 0) {
        sign = -1;
        work = -work;
    }
    return sign * (work / den);
}

int clamp8(int v) {
    if (v < 0) {
        return 0;
    }
    if (v > 255) {
        return 255;
    }
    return v;
}

int luma(int r, int g, int b) {
    return (299 * r + 587 * g + 114 * b) / 1000;
}

void eval_filter(Store &st, const Filter &filt, int r, int g, int b,
                 int &out_r, int &out_g, int &out_b) {
    const std::string &op = filt.op;
    if (op == "TINT") {
        out_r = clamp8(r + filt.a);
        out_g = clamp8(g + filt.b);
        out_b = clamp8(b + filt.c);
        return;
    }
    if (op == "SCALE") {
        out_r = clamp8(idiv(r * filt.a, 10000));
        out_g = clamp8(idiv(g * filt.b, 10000));
        out_b = clamp8(idiv(b * filt.c, 10000));
        return;
    }
    if (op == "CONTRAST") {
        out_r = clamp8(128 + idiv((r - 128) * filt.a, 10000));
        out_g = clamp8(128 + idiv((g - 128) * filt.a, 10000));
        out_b = clamp8(128 + idiv((b - 128) * filt.a, 10000));
        return;
    }
    if (op == "INVERT") {
        out_r = 255 - r;
        out_g = 255 - g;
        out_b = 255 - b;
        return;
    }
    if (op == "GRAY") {
        int y = luma(r, g, b);
        out_r = y;
        out_g = y;
        out_b = y;
        return;
    }
    if (op == "DUOTONE") {
        int y = luma(r, g, b);
        int v = clamp8(filt.a + idiv((filt.b - filt.a) * y, 255));
        out_r = v;
        out_g = v;
        out_b = v;
        return;
    }
    if (op == "CHAIN") {
        Filter *first = st.find_filter(filt.r1);
        Filter *second = st.find_filter(filt.r2);
        int mr = r;
        int mg = g;
        int mb = b;
        eval_filter(st, *first, r, g, b, mr, mg, mb);
        eval_filter(st, *second, mr, mg, mb, out_r, out_g, out_b);
        return;
    }
    out_r = r;
    out_g = g;
    out_b = b;
}

std::vector<int> apply_buffer(Store &st, const std::vector<int> &px, const Filter &filt, int bp) {
    std::vector<int> out;
    out.reserve(px.size());
    size_t i = 0;
    while (i + 2 < px.size()) {
        int r = px[i];
        int g = px[i + 1];
        int b = px[i + 2];
        int fr = 0;
        int fg = 0;
        int fb = 0;
        eval_filter(st, filt, r, g, b, fr, fg, fb);
        out.push_back(idiv(r * (10000 - bp) + fr * bp, 10000));
        out.push_back(idiv(g * (10000 - bp) + fg * bp, 10000));
        out.push_back(idiv(b * (10000 - bp) + fb * bp, 10000));
        i += 3;
    }
    return out;
}

std::vector<int> mix_buffer(Store &st, const std::vector<int> &px,
                            const Filter &left, const Filter &right, int t) {
    std::vector<int> out;
    out.reserve(px.size());
    size_t i = 0;
    while (i + 2 < px.size()) {
        int r = px[i];
        int g = px[i + 1];
        int b = px[i + 2];
        int lr = 0;
        int lg = 0;
        int lb = 0;
        int rr = 0;
        int rg = 0;
        int rb = 0;
        eval_filter(st, left, r, g, b, lr, lg, lb);
        eval_filter(st, right, r, g, b, rr, rg, rb);
        out.push_back(idiv(lr * (10000 - t) + rr * t, 10000));
        out.push_back(idiv(lg * (10000 - t) + rg * t, 10000));
        out.push_back(idiv(lb * (10000 - t) + rb * t, 10000));
        i += 3;
    }
    return out;
}

std::string format_stats(const Image &img) {
    int total = 0;
    int clipped = 0;
    std::vector<int> lum;
    for (int i = 0; i < img.n; i += 1) {
        int base = i * 3;
        int r = img.px[base];
        int g = img.px[base + 1];
        int b = img.px[base + 2];
        int y = luma(r, g, b);
        lum.push_back(y);
        total += y;
        if (r == 0 || g == 0 || b == 0 || r == 255 || g == 255 || b == 255) {
            clipped += 1;
        }
    }
    std::sort(lum.begin(), lum.end());
    int mean = total / img.n;
    int median = lum[(img.n - 1) / 2];
    return "STATS " + img.id + " pixels=" + std::to_string(img.n) +
           " mean=" + std::to_string(mean) + " median=" + std::to_string(median) +
           " min=" + std::to_string(lum[0]) + " max=" + std::to_string(lum[img.n - 1]) +
           " clipped=" + std::to_string(clipped);
}
