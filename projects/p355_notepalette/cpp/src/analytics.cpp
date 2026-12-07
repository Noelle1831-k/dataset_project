#include "app.hpp"

int tdiv(int a, int b) {
    if (b <= 0) {
        return 0;
    }
    if (a < 0) {
        return -((-a) / b);
    }
    return a / b;
}

int lum_of(const Color &col) {
    int total = col.r * 299 + col.g * 587 + col.b * 114;
    return total / 1000;
}

int hue_of(const Color &col) {
    int mx = col.r;
    if (col.g > mx) {
        mx = col.g;
    }
    if (col.b > mx) {
        mx = col.b;
    }
    int mn = col.r;
    if (col.g < mn) {
        mn = col.g;
    }
    if (col.b < mn) {
        mn = col.b;
    }
    int delta = mx - mn;
    if (delta == 0) {
        return -1;
    }
    int hue = 0;
    if (mx == col.r) {
        hue = tdiv(60 * (col.g - col.b), delta);
    } else if (mx == col.g) {
        hue = 120 + tdiv(60 * (col.b - col.r), delta);
    } else {
        hue = 240 + tdiv(60 * (col.r - col.g), delta);
    }
    if (hue < 0) {
        hue += 360;
    }
    if (hue >= 360) {
        hue -= 360;
    }
    return hue;
}

int bucket_of(const Color &col) {
    int hue = hue_of(col);
    if (hue < 0) {
        return -1;
    }
    return hue / 30;
}

int popcount(int mask) {
    int bits = 0;
    int rest = mask;
    while (rest != 0) {
        bits += rest & 1;
        rest = rest >> 1;
    }
    return bits;
}

int hue_mask(const std::vector<Color> &colors) {
    int mask = 0;
    for (size_t i = 0; i < colors.size(); i += 1) {
        int bucket = bucket_of(colors[i]);
        if (bucket >= 0) {
            mask = mask | (1 << bucket);
        }
    }
    return mask;
}

Stats palette_stats(const std::vector<Color> &colors) {
    Stats st;
    st.n = static_cast<int>(colors.size());
    st.avg = 0;
    st.minv = 0;
    st.maxv = 0;
    st.buckets = 0;
    st.contrast = 100;
    if (colors.empty()) {
        return st;
    }
    int total = 0;
    int lo = 255;
    int hi = 0;
    for (size_t i = 0; i < colors.size(); i += 1) {
        int value = lum_of(colors[i]);
        total += value;
        if (value < lo) {
            lo = value;
        }
        if (value > hi) {
            hi = value;
        }
    }
    st.avg = total / st.n;
    st.minv = lo;
    st.maxv = hi;
    st.buckets = popcount(hue_mask(colors));
    st.contrast = ((hi + 13) * 100) / (lo + 13);
    return st;
}

int score_of(const Stats &st) {
    int spread = st.maxv - st.minv;
    return st.buckets * 1000 + st.avg * 2 + spread;
}

GlobalStats aggregate_stats(Store &store) {
    GlobalStats g;
    g.palettes = store.count();
    g.colors = 0;
    g.avg = 0;
    g.buckets = 0;
    int total = 0;
    int mask = 0;
    std::vector<int> ids = store.ids();
    for (size_t i = 0; i < ids.size(); i += 1) {
        Palette *pal = store.get(ids[i]);
        if (pal == nullptr) {
            continue;
        }
        g.colors += static_cast<int>(pal->colors.size());
        mask = mask | hue_mask(pal->colors);
        for (size_t j = 0; j < pal->colors.size(); j += 1) {
            total += lum_of(pal->colors[j]);
        }
    }
    if (g.colors == 0) {
        return g;
    }
    g.avg = total / g.colors;
    g.buckets = popcount(mask);
    return g;
}

std::vector<std::string> stats_handle(Store &store, const std::vector<std::string> &toks) {
    std::vector<std::string> lines;
    if (!arity(static_cast<int>(toks.size()), 1, 1)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    std::string target;
    for (size_t i = 0; i < toks[1].size(); i += 1) {
        char c = toks[1][i];
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
        target.push_back(c);
    }
    if (target == "ALL") {
        GlobalStats g = aggregate_stats(store);
        lines.push_back("SA " + std::to_string(g.palettes) + " " + std::to_string(g.colors) +
                        " " + std::to_string(g.avg) + " " + std::to_string(g.buckets));
        return lines;
    }
    int pid = 0;
    if (!parse_uint(toks[1], 1, 999999, pid)) {
        lines.push_back("ERR ARGS");
        return lines;
    }
    Palette *pal = store.get(pid);
    if (pal == nullptr) {
        lines.push_back("ERR NOENT");
        return lines;
    }
    Stats st = palette_stats(pal->colors);
    lines.push_back("S " + std::to_string(pid) + " " + std::to_string(st.n) + " " +
                    std::to_string(st.avg) + " " + std::to_string(st.minv) + " " +
                    std::to_string(st.maxv) + " " + std::to_string(st.buckets) + " " +
                    std::to_string(st.contrast));
    return lines;
}
