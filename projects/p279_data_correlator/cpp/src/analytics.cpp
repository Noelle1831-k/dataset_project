#include "app.hpp"

long long isqrt(long long value) {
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

static void moments(const Dataset &item, long long &sx, long long &sy,
                    long long &sxx, long long &syy, long long &sxy) {
    sx = 0;
    sy = 0;
    sxx = 0;
    syy = 0;
    sxy = 0;
    for (int i = 0; i < item.size(); ++i) {
        long long x = item.xs[i];
        long long y = item.ys[i];
        sx += x;
        sy += y;
        sxx += x * x;
        syy += y * y;
        sxy += x * y;
    }
}

bool pearsonBps(const Dataset &item, int &out) {
    int n = item.size();
    if (n < 2) {
        return false;
    }
    long long sx = 0;
    long long sy = 0;
    long long sxx = 0;
    long long syy = 0;
    long long sxy = 0;
    moments(item, sx, sy, sxx, syy, sxy);
    long long a = (long long)n * sxx - sx * sx;
    long long b = (long long)n * syy - sy * sy;
    long long d = (long long)n * sxy - sx * sy;
    if (a <= 0 || b <= 0) {
        return false;
    }
    long long scale = isqrt(a * b);
    if (scale == 0) {
        return false;
    }
    long long absd = d < 0 ? -d : d;
    long long mag = absd * BPS / scale;
    if (mag > BPS) {
        mag = BPS;
    }
    out = (int)(d < 0 ? -mag : mag);
    return true;
}

static void doubledRanks(const std::vector<int> &values,
                         std::vector<int> &ranks) {
    int n = (int)values.size();
    std::vector<int> order(n);
    for (int i = 0; i < n; ++i) {
        order[i] = i;
    }
    std::sort(order.begin(), order.end(), [&values](int l, int r) {
        if (values[l] != values[r]) {
            return values[l] < values[r];
        }
        return l < r;
    });
    ranks.assign(n, 0);
    int i = 0;
    while (i < n) {
        int j = i;
        while (j + 1 < n && values[order[j + 1]] == values[order[i]]) {
            j += 1;
        }
        int doubled = 2 * (i + 1) + (j - i);
        for (int k = i; k <= j; ++k) {
            ranks[order[k]] = doubled;
        }
        i = j + 1;
    }
}

bool spearmanBps(const Dataset &item, int &out) {
    int n = item.size();
    if (n < 2) {
        return false;
    }
    std::vector<int> rx;
    std::vector<int> ry;
    doubledRanks(item.xs, rx);
    doubledRanks(item.ys, ry);
    long long d2sum = 0;
    for (int i = 0; i < n; ++i) {
        long long diff = (long long)rx[i] - ry[i];
        d2sum += diff * diff;
    }
    long long den = 2LL * n * ((long long)n * n - 1);
    long long num = 3 * d2sum * BPS;
    out = (int)(BPS - num / den);
    return true;
}

std::string handleCorr(Store &store, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return ERR_SYNTAX;
    }
    Dataset *item = store.find(toks[1]);
    if (item == NULL) {
        return ERR_NO_DS;
    }
    if (item->size() < 2) {
        return ERR_SMALL;
    }
    int p = 0;
    if (!pearsonBps(*item, p)) {
        return ERR_DEGENERATE;
    }
    int s = 0;
    spearmanBps(*item, s);
    return "OK n=" + std::to_string(item->size()) + " pearson=" +
           std::to_string(p) + " spearman=" + std::to_string(s);
}

static long long truncMean(long long total, int n) {
    if (n == 0) {
        return 0;
    }
    if (total >= 0) {
        return total / n;
    }
    return -((-total) / n);
}

std::string handleStats(Store &store, const std::vector<std::string> &toks) {
    if (toks.size() != 2) {
        return ERR_SYNTAX;
    }
    Dataset *item = store.find(toks[1]);
    if (item == NULL) {
        return ERR_NO_DS;
    }
    long long sx = 0;
    long long sy = 0;
    long long sxx = 0;
    long long syy = 0;
    long long sxy = 0;
    moments(*item, sx, sy, sxx, syy, sxy);
    int n = item->size();
    long long mx = truncMean(sx, n);
    long long my = truncMean(sy, n);
    long long vx = 0;
    long long vy = 0;
    if (n > 0) {
        long long den = (long long)n * n;
        vx = ((long long)n * sxx - sx * sx) * BPS / den;
        vy = ((long long)n * syy - sy * sy) * BPS / den;
    }
    return "OK n=" + std::to_string(n) + " sx=" + std::to_string(sx) +
           " sy=" + std::to_string(sy) + " mx=" + std::to_string(mx) +
           " my=" + std::to_string(my) + " vx=" + std::to_string(vx) +
           " vy=" + std::to_string(vy);
}
