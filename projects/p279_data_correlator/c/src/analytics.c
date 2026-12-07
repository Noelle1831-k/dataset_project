#include "app.h"

long long isqrt_ll(long long value) {
    if (value <= 0) {
        return 0;
    }
    long long root = value;
    long long next = (root + 1) / 2;
    while (next < root) {
        root = next;
        next = (root + value / root) / 2;
    }
    return root;
}

static void moments(const Dataset *d, long long *sx, long long *sy,
                    long long *sxx, long long *syy, long long *sxy) {
    long long ax = 0;
    long long ay = 0;
    long long xx = 0;
    long long yy = 0;
    long long xy = 0;
    for (int i = 0; i < d->n; i += 1) {
        long long x = d->xs[i];
        long long y = d->ys[i];
        ax += x;
        ay += y;
        xx += x * x;
        yy += y * y;
        xy += x * y;
    }
    *sx = ax;
    *sy = ay;
    *sxx = xx;
    *syy = yy;
    *sxy = xy;
}

int pearson_bps(const Dataset *d, int *out) {
    long long sx = 0;
    long long sy = 0;
    long long sxx = 0;
    long long syy = 0;
    long long sxy = 0;
    if (d->n < 2) {
        return 0;
    }
    moments(d, &sx, &sy, &sxx, &syy, &sxy);
    long long a = (long long)d->n * sxx - sx * sx;
    long long b = (long long)d->n * syy - sy * sy;
    long long diff = (long long)d->n * sxy - sx * sy;
    if (a <= 0 || b <= 0) {
        return 0;
    }
    long long scale = isqrt_ll(a * b);
    if (scale == 0) {
        return 0;
    }
    long long absd = diff < 0 ? -diff : diff;
    long long mag = absd * BPS / scale;
    if (mag > BPS) {
        mag = BPS;
    }
    *out = (int)(diff < 0 ? -mag : mag);
    return 1;
}

static void doubled_ranks(const int *values, int n, int *ranks) {
    int order[MAX_POINTS];
    for (int i = 0; i < n; i += 1) {
        order[i] = i;
    }
    for (int i = 1; i < n; i += 1) {
        int key = order[i];
        int j = i - 1;
        while (j >= 0 && values[order[j]] > values[key]) {
            order[j + 1] = order[j];
            j -= 1;
        }
        order[j + 1] = key;
    }
    for (int i = 0; i < n; i += 1) {
        ranks[i] = 0;
    }
    int i = 0;
    while (i < n) {
        int j = i;
        while (j + 1 < n && values[order[j + 1]] == values[order[i]]) {
            j += 1;
        }
        int doubled = 2 * (i + 1) + (j - i);
        for (int k = i; k <= j; k += 1) {
            ranks[order[k]] = doubled;
        }
        i = j + 1;
    }
}

int spearman_bps(const Dataset *d, int *out) {
    int rx[MAX_POINTS];
    int ry[MAX_POINTS];
    if (d->n < 2) {
        return 0;
    }
    doubled_ranks(d->xs, d->n, rx);
    doubled_ranks(d->ys, d->n, ry);
    long long d2sum = 0;
    for (int i = 0; i < d->n; i += 1) {
        long long diff = (long long)rx[i] - ry[i];
        d2sum += diff * diff;
    }
    long long den = 2LL * d->n * ((long long)d->n * d->n - 1);
    long long num = 3 * d2sum * BPS;
    *out = (int)(BPS - num / den);
    return 1;
}

void cmd_corr(Store *st, char *toks[], int nt) {
    if (nt != 2) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    Dataset *d = store_find(st, toks[1]);
    if (d == NULL) {
        printf("%s\n", ERR_NO_DS);
        return;
    }
    if (d->n < 2) {
        printf("%s\n", ERR_SMALL);
        return;
    }
    int p = 0;
    if (!pearson_bps(d, &p)) {
        printf("%s\n", ERR_DEGENERATE);
        return;
    }
    int s = 0;
    spearman_bps(d, &s);
    printf("OK n=%d pearson=%d spearman=%d\n", d->n, p, s);
}

static long long trunc_mean(long long total, int n) {
    if (n == 0) {
        return 0;
    }
    if (total >= 0) {
        return total / n;
    }
    return -((-total) / n);
}

void cmd_stats(Store *st, char *toks[], int nt) {
    if (nt != 2) {
        printf("%s\n", ERR_SYNTAX);
        return;
    }
    Dataset *d = store_find(st, toks[1]);
    if (d == NULL) {
        printf("%s\n", ERR_NO_DS);
        return;
    }
    long long sx = 0;
    long long sy = 0;
    long long sxx = 0;
    long long syy = 0;
    long long sxy = 0;
    moments(d, &sx, &sy, &sxx, &syy, &sxy);
    long long mx = trunc_mean(sx, d->n);
    long long my = trunc_mean(sy, d->n);
    long long vx = 0;
    long long vy = 0;
    if (d->n > 0) {
        long long den = (long long)d->n * d->n;
        vx = ((long long)d->n * sxx - sx * sx) * BPS / den;
        vy = ((long long)d->n * syy - sy * sy) * BPS / den;
    }
    printf("OK n=%d sx=%lld sy=%lld mx=%lld my=%lld vx=%lld vy=%lld\n",
           d->n, sx, sy, mx, my, vx, vy);
}
