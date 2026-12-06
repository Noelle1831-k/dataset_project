"""Aggregate statistics and sliding-window trend detection."""

import parser
import query

BASIS = 10000


def mean_severity(items):
    """Floor of sum*10000/count as integer basis points."""
    if not items:
        return 0
    total = 0
    for item in items:
        total += item["severity"]
    return (total * BASIS) // len(items)


def median_severity(items):
    """Integer middle of the sorted severities (lower middle for even)."""
    if not items:
        return 0
    values = sorted(item["severity"] for item in items)
    size = len(values)
    if size % 2 == 1:
        return values[size // 2]
    low = values[size // 2 - 1]
    high = values[size // 2]
    return (low + high) // 2


def totals_by_symptom(items):
    """Accumulate severity per symptom name, ties broken by name."""
    totals = {}
    for item in items:
        name = item["symptom"]
        if name in totals:
            totals[name] += item["severity"]
        else:
            totals[name] = item["severity"]
    return totals


def peak_symptom(items):
    """Highest total severity, lexicographically smallest name on ties."""
    totals = totals_by_symptom(items)
    if not totals:
        return "-"
    best_name = None
    best_total = -1
    for name in sorted(totals):
        value = totals[name]
        if value > best_total:
            best_total = value
            best_name = name
    return best_name


def handle_stats(ctx):
    """STATS emits one summary row plus END 1."""
    items = ctx["store"]["records"]
    duration = 0
    for item in items:
        duration += item["duration"]
    line = "S count={0} symptoms={1} total={2} mean={3} median={4} peak={5}".format(
        len(items), query.count_symptoms(ctx), duration,
        mean_severity(items), median_severity(items), peak_symptom(items),
    )
    return [line, "END 1"]


def trend_window(items, window):
    """Slide a fixed window over day order, earliest best start wins."""
    ordered = sorted(items, key=lambda item: (item["day"], item["id"]))
    size = len(ordered)
    width = window
    if width > size:
        width = size
    running = 0
    for index in range(width):
        running += ordered[index]["severity"]
    best_sum = running
    best_start = 0
    start = 0
    while start + width < size:
        running -= ordered[start]["severity"]
        running += ordered[start + width]["severity"]
        start += 1
        if running > best_sum:
            best_sum = running
            best_start = start
    head = ordered[best_start]
    mean = (best_sum * BASIS) // width
    return head["day"], mean


def handle_trend(ctx, toks):
    """TREND <symptom|*> <window> emits 'T <sym> <n> <day> <meanBps>'."""
    selector = toks[1]
    if not parser.is_selector(selector):
        return ["ERR BAD_SYMPTOM"]
    window = parser.parse_range(toks[2], 1, 20)
    if window is None:
        return ["ERR BAD_WINDOW"]
    items = query.collect(ctx, selector)
    if not items:
        return ["T {0} 0 -1 0".format(selector), "END 1"]
    day, mean = trend_window(items, window)
    line = "T {0} {1} {2} {3}".format(selector, len(items), day, mean)
    return [line, "END 1"]
