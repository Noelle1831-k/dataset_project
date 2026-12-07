#include "app.h"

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

void eval_filter(Store *st, const Filter *f, int r, int g, int b,
                 int *orr, int *og, int *ob) {
    if (strcmp(f->op, "TINT") == 0) {
        *orr = clamp8(r + f->a);
        *og = clamp8(g + f->b);
        *ob = clamp8(b + f->c);
        return;
    }
    if (strcmp(f->op, "SCALE") == 0) {
        *orr = clamp8(idiv(r * f->a, 10000));
        *og = clamp8(idiv(g * f->b, 10000));
        *ob = clamp8(idiv(b * f->c, 10000));
        return;
    }
    if (strcmp(f->op, "CONTRAST") == 0) {
        *orr = clamp8(128 + idiv((r - 128) * f->a, 10000));
        *og = clamp8(128 + idiv((g - 128) * f->a, 10000));
        *ob = clamp8(128 + idiv((b - 128) * f->a, 10000));
        return;
    }
    if (strcmp(f->op, "INVERT") == 0) {
        *orr = 255 - r;
        *og = 255 - g;
        *ob = 255 - b;
        return;
    }
    if (strcmp(f->op, "GRAY") == 0) {
        int y = luma(r, g, b);
        *orr = y;
        *og = y;
        *ob = y;
        return;
    }
    if (strcmp(f->op, "DUOTONE") == 0) {
        int y = luma(r, g, b);
        int v = clamp8(f->a + idiv((f->b - f->a) * y, 255));
        *orr = v;
        *og = v;
        *ob = v;
        return;
    }
    if (strcmp(f->op, "CHAIN") == 0) {
        Filter *first = store_find_filter(st, f->r1);
        Filter *second = store_find_filter(st, f->r2);
        int mr = 0;
        int mg = 0;
        int mb = 0;
        eval_filter(st, first, r, g, b, &mr, &mg, &mb);
        eval_filter(st, second, mr, mg, mb, orr, og, ob);
        return;
    }
    *orr = r;
    *og = g;
    *ob = b;
}

void apply_buffer(Store *st, const Image *img, const Filter *f, int bp,
                  unsigned char *dst) {
    for (int i = 0; i < img->n; i += 1) {
        int base = i * 3;
        int r = img->px[base];
        int g = img->px[base + 1];
        int b = img->px[base + 2];
        int fr = 0;
        int fg = 0;
        int fb = 0;
        eval_filter(st, f, r, g, b, &fr, &fg, &fb);
        dst[base] = (unsigned char)idiv(r * (10000 - bp) + fr * bp, 10000);
        dst[base + 1] = (unsigned char)idiv(g * (10000 - bp) + fg * bp, 10000);
        dst[base + 2] = (unsigned char)idiv(b * (10000 - bp) + fb * bp, 10000);
    }
}

void mix_buffer(Store *st, const Image *img, const Filter *lf,
                const Filter *rf, int t, unsigned char *dst) {
    for (int i = 0; i < img->n; i += 1) {
        int base = i * 3;
        int r = img->px[base];
        int g = img->px[base + 1];
        int b = img->px[base + 2];
        int lr = 0;
        int lg = 0;
        int lb = 0;
        int rr = 0;
        int rg = 0;
        int rb = 0;
        eval_filter(st, lf, r, g, b, &lr, &lg, &lb);
        eval_filter(st, rf, r, g, b, &rr, &rg, &rb);
        dst[base] = (unsigned char)idiv(lr * (10000 - t) + rr * t, 10000);
        dst[base + 1] = (unsigned char)idiv(lg * (10000 - t) + rg * t, 10000);
        dst[base + 2] = (unsigned char)idiv(lb * (10000 - t) + rb * t, 10000);
    }
}

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

void print_stats(const Image *img) {
    int lum[MAX_PIXELS];
    int total = 0;
    int clipped = 0;
    for (int i = 0; i < img->n; i += 1) {
        int base = i * 3;
        int r = img->px[base];
        int g = img->px[base + 1];
        int b = img->px[base + 2];
        int y = luma(r, g, b);
        lum[i] = y;
        total += y;
        if (r == 0 || g == 0 || b == 0 || r == 255 || g == 255 || b == 255) {
            clipped += 1;
        }
    }
    qsort(lum, (size_t)img->n, sizeof(int), cmp_int);
    int mean = total / img->n;
    int median = lum[(img->n - 1) / 2];
    printf("STATS %s pixels=%d mean=%d median=%d min=%d max=%d clipped=%d\n",
           img->id, img->n, mean, median, lum[0], lum[img->n - 1], clipped);
}
