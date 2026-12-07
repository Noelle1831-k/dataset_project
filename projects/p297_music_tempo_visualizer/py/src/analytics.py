"""Aggregate tempo statistics and report lines."""


def delta_total(values):
    total = 0
    for i in range(1, len(values)):
        diff = values[i] - values[i - 1]
        if diff < 0:
            diff = -diff
        total += diff
    return total


def deviation_total(values, base):
    total = 0
    for value in values:
        diff = value - base
        if diff < 0:
            diff = -diff
        total += diff
    return total


def peak_sample(samples):
    if not samples:
        return -1
    best_ms = samples[0][0]
    best_bpm = samples[0][1]
    for pair in samples[1:]:
        if pair[1] > best_bpm:
            best_bpm = pair[1]
            best_ms = pair[0]
    return best_ms


def compute(track):
    values = track.bpm_values()
    count = len(values)
    base = track.base
    if count == 0:
        return {"n": 0, "base": base, "min": 0, "max": 0, "avg": 0,
                "median": 0, "spread": 0, "delta": 0, "dev": 0, "peak_ms": -1}
    ordered = sorted(values)
    low = ordered[0]
    high = ordered[-1]
    total = sum(values)
    avg = total // count
    median = ordered[count // 2]
    return {"n": count, "base": base, "min": low, "max": high, "avg": avg,
            "median": median, "spread": high - low,
            "delta": delta_total(values), "dev": deviation_total(values, base),
            "peak_ms": peak_sample(track.samples)}


def format_stats(track):
    stats = compute(track)
    return "STATS %s %d %d %d %d %d %d %d %d %d %d" % (
        track.tid, stats["n"], stats["base"], stats["min"], stats["max"],
        stats["avg"], stats["median"], stats["spread"], stats["delta"],
        stats["dev"], stats["peak_ms"])
