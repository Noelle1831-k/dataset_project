"""Integer correlation analytics: percentile-free Pearson and Spearman."""

from parser import ERR_DEGENERATE, ERR_NO_DS, ERR_SMALL, ERR_SYNTAX
from store import MAX_DATASETS

BPS = 10000


def isqrt(value):
    if value <= 0:
        return 0
    root = value
    nxt = (root + 1) // 2
    while nxt < root:
        root = nxt
        nxt = (root + value // root) // 2
    return root


def moments(item):
    n = item.size()
    sx = 0
    sy = 0
    sxx = 0
    syy = 0
    sxy = 0
    for i in range(n):
        x = item.xs[i]
        y = item.ys[i]
        sx += x
        sy += y
        sxx += x * x
        syy += y * y
        sxy += x * y
    return n, sx, sy, sxx, syy, sxy


def pearson_bps(item):
    n, sx, sy, sxx, syy, sxy = moments(item)
    if n < 2:
        return None
    a = n * sxx - sx * sx
    b = n * syy - sy * sy
    d = n * sxy - sx * sy
    if a <= 0 or b <= 0:
        return None
    scale = isqrt(a * b)
    if scale == 0:
        return None
    mag = abs(d) * BPS // scale
    if mag > BPS:
        mag = BPS
    if d < 0:
        return -mag
    return mag


def doubled_ranks(values):
    order = sorted(range(len(values)), key=lambda i: (values[i], i))
    ranks = [0] * len(values)
    i = 0
    while i < len(order):
        j = i
        while j + 1 < len(order) and values[order[j + 1]] == values[order[i]]:
            j += 1
        doubled = 2 * (i + 1) + (j - i)
        for k in range(i, j + 1):
            ranks[order[k]] = doubled
        i = j + 1
    return ranks


def spearman_bps(item):
    n = item.size()
    if n < 2:
        return None
    rx = doubled_ranks(item.xs)
    ry = doubled_ranks(item.ys)
    d2sum = 0
    for i in range(n):
        diff = rx[i] - ry[i]
        d2sum += diff * diff
    den = 2 * n * (n * n - 1)
    return BPS - (3 * d2sum * BPS) // den


def handle_corr(store, toks):
    if len(toks) != 2:
        return ERR_SYNTAX
    item = store.get(toks[1])
    if item is None:
        return ERR_NO_DS
    if item.size() < 2:
        return ERR_SMALL
    p = pearson_bps(item)
    if p is None:
        return ERR_DEGENERATE
    s = spearman_bps(item)
    return "OK n=%d pearson=%d spearman=%d" % (item.size(), p, s)


def trunc_mean(total, n):
    if n == 0:
        return 0
    if total >= 0:
        return total // n
    return -((-total) // n)


def handle_stats(store, toks):
    if len(toks) != 2:
        return ERR_SYNTAX
    item = store.get(toks[1])
    if item is None:
        return ERR_NO_DS
    n, sx, sy, sxx, syy, _sxy = moments(item)
    mx = trunc_mean(sx, n)
    my = trunc_mean(sy, n)
    if n == 0:
        vx = 0
        vy = 0
    else:
        vx = (n * sxx - sx * sx) * BPS // (n * n)
        vy = (n * syy - sy * sy) * BPS // (n * n)
    return "OK n=%d sx=%d sy=%d mx=%d my=%d vx=%d vy=%d" % (
        n, sx, sy, mx, my, vx, vy)
