"""Aggregate statistics and sliding-window burst detection."""

import parser


def score_summary(events):
    """Return (count, total, avg, median, max, min) with integer division."""
    count = len(events)
    if count == 0:
        return 0, 0, 0, 0, 0, 0
    total = 0
    highest = parser.SCORE_MIN
    lowest = parser.SCORE_MAX
    scores = []
    for event in events:
        total += event.score
        if event.score > highest:
            highest = event.score
        if event.score < lowest:
            lowest = event.score
        scores.append(event.score)
    scores.sort()
    middle = count // 2
    if count % 2 == 1:
        median = scores[middle]
    else:
        median = (scores[middle - 1] + scores[middle]) // 2
    return count, total, total // count, median, highest, lowest


def category_totals(events):
    """Map category -> [count, score total], sorted by category name."""
    buckets = {}
    for event in events:
        if event.cat not in buckets:
            buckets[event.cat] = [0, 0]
        buckets[event.cat][0] += 1
        buckets[event.cat][1] += event.score
    return buckets


def cmd_stats(store, args):
    if len(args) != 0:
        return ["ERR E_CMD"]
    events = store.values()
    count, total, avg, median, highest, lowest = score_summary(events)
    buckets = category_totals(events)
    head = "OK %d %d %d %d %d %d %d" % (count, total, avg, median, highest, lowest, len(buckets))
    lines = [head]
    for cat in sorted(buckets.keys()):
        cell = buckets[cat]
        lines.append("%s %d %d" % (cat, cell[0], cell[1]))
    return lines


def widest_window(events, window):
    """Largest event count inside an inclusive ts span; smallest start ts."""
    if len(events) == 0:
        return 0, 0
    ordered = sorted(events, key=lambda ev: (ev.ts, ev.eid))
    best = 0
    best_start = 0
    left = 0
    right = 0
    while right < len(ordered):
        while ordered[right].ts - ordered[left].ts > window:
            left += 1
        span = right - left + 1
        if span > best:
            best = span
            best_start = ordered[left].ts
        right += 1
    return best, best_start


def cmd_hunt(store, args):
    if len(args) != 2:
        return ["ERR E_CMD"]
    window = parser.parse_int(args[0], 1, parser.WINDOW_MAX)
    if window is None:
        return ["ERR E_RANGE"]
    mincount = parser.parse_int(args[1], 2, parser.MINCOUNT_MAX)
    if mincount is None:
        return ["ERR E_RANGE"]
    grouped = {}
    for event in store.values():
        if event.host not in grouped:
            grouped[event.host] = []
        grouped[event.host].append(event)
    hits = []
    for host in grouped:
        best, start = widest_window(grouped[host], window)
        if best >= mincount:
            hits.append((best, host, start))
    hits.sort(key=lambda row: (-row[0], row[1]))
    lines = ["OK " + str(len(hits))]
    for best, host, start in hits:
        lines.append("%s %d %d" % (host, best, start))
    return lines
