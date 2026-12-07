"""Integer ramp interpolation, stop color encoding and aggregate statistics."""

import parser
import query

SAMPLE_MIN = 2
SAMPLE_MAX = 64


def hex_of(r, g, b):
    return "%02X%02X%02X" % (r, g, b)


def lerp(a, b, num, den):
    """Linear blend truncated toward zero; den is always positive."""
    delta = (b - a) * num
    if delta >= 0:
        return a + delta // den
    return a - ((-delta) // den)


def sample_lines(g, n):
    stops = g.sorted_stops()
    lines = ["SAMPLES %d" % n]
    for i in range(n):
        pos = (i * 100) // (n - 1)
        if pos <= stops[0][0]:
            r, gg, b = stops[0][1], stops[0][2], stops[0][3]
        elif pos >= stops[-1][0]:
            r, gg, b = stops[-1][1], stops[-1][2], stops[-1][3]
        else:
            idx = query.coverage(stops, pos)
            left = stops[idx]
            right = stops[idx + 1]
            den = right[0] - left[0]
            num = pos - left[0]
            r = lerp(left[1], right[1], num, den)
            gg = lerp(left[2], right[2], num, den)
            b = lerp(left[3], right[3], num, den)
        lines.append("%d %s" % (pos, hex_of(r, gg, b)))
    return lines


def handle_sample(store, args):
    if len(args) != 2:
        return ["ERR ARG"]
    gid, n_tok = args
    if not parser.valid_id(gid):
        return ["ERR ID"]
    g = store.get(gid)
    if g is None:
        return ["ERR NOID"]
    n = parser.as_int(n_tok)
    if not parser.in_range(n, SAMPLE_MIN, SAMPLE_MAX):
        return ["ERR RANGE"]
    if g.count() == 0:
        return ["ERR EMPTY"]
    return sample_lines(g, n)


def stats_lines(store):
    ids = store.ids()
    count = len(ids)
    linear = 0
    radial = 0
    maxstops = 0
    op_total = 0
    lum_total = 0
    dark = 0
    spans = []
    for gid in ids:
        g = store.get(gid)
        if g.gtype == "linear":
            linear += 1
        else:
            radial += 1
        sc = g.count()
        if sc > maxstops:
            maxstops = sc
        op_total += g.opacity
        ml = g.mean_lum()
        lum_total += ml
        if ml < query.DARK_LIMIT:
            dark += 1
        spans.append(g.span())
    bright = count - dark
    meanop = op_total // count if count > 0 else 0
    meanlum = lum_total // count if count > 0 else 0
    spans.sort()
    median = spans[(len(spans) - 1) // 2] if spans else 0
    stops_total = query.stop_count(store, "all")
    return ["STATS count=%d linear=%d radial=%d stops=%d meanop=%d medianspan=%d maxstops=%d meanlum=%d dark=%d bright=%d"
            % (count, linear, radial, stops_total, meanop, median, maxstops, meanlum, dark, bright)]
