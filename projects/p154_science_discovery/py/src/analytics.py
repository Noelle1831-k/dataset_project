"""Aggregate statistics, medians, outlier counts and report formatting."""

LOW_CUT = 2500
HIGH_CUT = 7500


def median_lower(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    idx = (len(ordered) - 1) // 2
    return ordered[idx]


def do_stats(store, parts):
    if len(parts) != 1:
        return ["ERR BAD_ARG"]
    exps = store.live_exps()
    trials = store.live_trials()
    yield_sum = 0
    spent = 0
    budget = 0
    for e in exps:
        yield_sum += e.yield_sum
        spent += e.spent
        budget += e.budget
    scores = []
    low = 0
    high = 0
    for t in trials:
        scores.append(t.score)
        if t.score < LOW_CUT:
            low += 1
        elif t.score > HIGH_CUT:
            high += 1
    avg = 0
    if len(trials) > 0:
        avg = yield_sum // len(trials)
    med = median_lower(scores)
    out = []
    out.append("STATS TOTAL %d %d %d %d %d" % (
        len(exps), len(trials), yield_sum, spent, budget))
    out.append("STATS AVG %d" % avg)
    out.append("STATS MEDIAN %d" % med)
    out.append("STATS OUTLIERS %d %d" % (low, high))
    sums = {}
    for e in exps:
        prev = sums.get(e.field)
        if prev is None:
            sums[e.field] = e.yield_sum
        else:
            sums[e.field] = prev + e.yield_sum
    out.append("STATS FIELDS %d" % len(sums))
    best = None
    best_sum = 0
    for name in sorted(sums.keys()):
        val = sums[name]
        if best is None or val > best_sum:
            best = name
            best_sum = val
    if best is None:
        out.append("STATS TOPFIELD NONE 0")
    else:
        out.append("STATS TOPFIELD %s %d" % (best, best_sum))
    return out
