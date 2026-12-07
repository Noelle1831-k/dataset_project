#include "app.h"

int tdiv(int a, int b) {
    if (b <= 0) {
        return 0;
    }
    if (a < 0) {
        return -((-a) / b);
    }
    return a / b;
}

int lum_of(const Color *col) {
    int total = col->r * 299 + col->g * 587 + col->b * 114;
    return total / 1000;
}

int hue_of(const Color *col) {
    int mx = col->r;
    if (col->g > mx) {
        mx = col->g;
    }
    if (col->b > mx) {
        mx = col->b;
    }
    int mn = col->r;
    if (col->g < mn) {
        mn = col->g;
    }
    if (col->b < mn) {
        mn = col->b;
    }
    int delta = mx - mn;
    if (delta == 0) {
        return -1;
    }
    int hue = 0;
    if (mx == col->r) {
        hue = tdiv(60 * (col->g - col->b), delta);
    } else if (mx == col->g) {
        hue = 120 + tdiv(60 * (col->b - col->r), delta);
    } else {
        hue = 240 + tdiv(60 * (col->r - col->g), delta);
    }
    if (hue < 0) {
        hue += 360;
    }
    if (hue >= 360) {
        hue -= 360;
    }
    return hue;
}

int bucket_of(const Color *col) {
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

int hue_mask(const Palette *pal) {
    int mask = 0;
    int i = 0;
    while (i < pal->count) {
        int bucket = bucket_of(&pal->colors[i]);
        if (bucket >= 0) {
            mask = mask | (1 << bucket);
        }
        i += 1;
    }
    return mask;
}

Stats palette_stats(const Palette *pal) {
    Stats st;
    st.n = pal->count;
    st.avg = 0;
    st.minv = 0;
    st.maxv = 0;
    st.buckets = 0;
    st.contrast = 100;
    if (pal->count == 0) {
        return st;
    }
    int total = 0;
    int lo = 255;
    int hi = 0;
    int i = 0;
    while (i < pal->count) {
        int value = lum_of(&pal->colors[i]);
        total += value;
        if (value < lo) {
            lo = value;
        }
        if (value > hi) {
            hi = value;
        }
        i += 1;
    }
    st.avg = total / st.n;
    st.minv = lo;
    st.maxv = hi;
    st.buckets = popcount(hue_mask(pal));
    st.contrast = ((hi + 13) * 100) / (lo + 13);
    return st;
}

int score_of(const Stats *st) {
    int spread = st->maxv - st->minv;
    return st->buckets * 1000 + st->avg * 2 + spread;
}

GlobalStats aggregate_stats(Store *st) {
    GlobalStats g;
    g.palettes = st->count;
    g.colors = 0;
    g.avg = 0;
    g.buckets = 0;
    int total = 0;
    int mask = 0;
    int i = 0;
    while (i < st->count) {
        Palette *pal = &st->items[i];
        g.colors += pal->count;
        mask = mask | hue_mask(pal);
        int j = 0;
        while (j < pal->count) {
            total += lum_of(&pal->colors[j]);
            j += 1;
        }
        i += 1;
    }
    if (g.colors == 0) {
        return g;
    }
    g.avg = total / g.colors;
    g.buckets = popcount(mask);
    return g;
}

void stats_handle(Store *st, const Tokens *t) {
    if (!arity(t, 1, 1)) {
        printf("ERR ARGS\n");
        return;
    }
    char target[TOKEN_LEN];
    upper_copy(t->tok[1], target, sizeof(target));
    if (strcmp(target, "ALL") == 0) {
        GlobalStats g = aggregate_stats(st);
        printf("SA %d %d %d %d\n", g.palettes, g.colors, g.avg, g.buckets);
        return;
    }
    int pid = 0;
    if (!parse_uint(t->tok[1], 1, 999999, &pid)) {
        printf("ERR ARGS\n");
        return;
    }
    Palette *pal = store_get(st, pid);
    if (pal == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    Stats s = palette_stats(pal);
    printf("S %d %d %d %d %d %d %d\n", pid, s.n, s.avg, s.minv, s.maxv,
           s.buckets, s.contrast);
}
