"""Exact integer trend metrics and aggregate statistics."""

import query


def trend_metrics(series, window=0):
    length = series.length()
    width = length if window == 0 else window
    start = length - width
    first = series.values[start]
    last = series.values[-1]
    delta = last - first
    gross = 0
    index = start + 1
    while index < length:
        diff = series.values[index] - series.values[index - 1]
        gross += abs(diff)
        index += 1
    if gross == 0:
        score = 0
    elif delta >= 0:
        score = (delta * 10000) // gross
    else:
        score = -(((-delta) * 10000) // gross)
    vol = gross // (width - 1)
    return {
        "window": width,
        "first": first,
        "last": last,
        "delta": delta,
        "gross": gross,
        "score": score,
        "vol": vol,
        "dir": query.classify(score),
    }


def _trunc_half(total):
    if total >= 0:
        return total // 2
    return -((-total) // 2)


def statistics(store):
    series_count = len(store.items)
    if series_count == 0:
        return {"series": 0, "points": 0, "mean_len": 0, "median": 0,
                "up": 0, "down": 0, "flat": 0, "best": 0, "best_score": 0}
    points = store.total_points()
    mean_len = points // series_count
    counts = {"UP": 0, "DOWN": 0, "FLAT": 0}
    scored = []
    for series in store.ordered():
        metric = trend_metrics(series)
        counts[metric["dir"]] += 1
        scored.append((series, metric))
    latest = sorted(series.latest() for series in store.items.values())
    middle = series_count // 2
    if series_count % 2 == 1:
        median = latest[middle]
    else:
        median = _trunc_half(latest[middle - 1] + latest[middle])
    best_series, best_metric = max(
        scored, key=lambda pair: (pair[1]["score"], -pair[1]["vol"], -pair[0].id))
    return {
        "series": series_count,
        "points": points,
        "mean_len": mean_len,
        "median": median,
        "up": counts["UP"],
        "down": counts["DOWN"],
        "flat": counts["FLAT"],
        "best": best_series.id,
        "best_score": best_metric["score"],
    }
