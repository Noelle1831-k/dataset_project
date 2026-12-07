"""Aggregate statistics and budgeted 0/1 knapsack drill planning."""

from parser import OUTLIER_DELTA
from query import collect_scores, score_span


def summarize(records):
    count = len(records)
    if count == 0:
        return (0, 0, 0, 0, 0, 0, 0)
    scores = collect_scores(records)
    scores.sort()
    total_score = 0
    total_frames = 0
    for rec in records:
        total_score += rec.score
        total_frames += rec.frames
    mean = total_score // count
    if count % 2 == 0:
        median = (scores[count // 2 - 1] + scores[count // 2]) // 2
    else:
        median = scores[count // 2]
    low, high = score_span(scores)
    outliers = 0
    for value in scores:
        if abs(value - mean) > OUTLIER_DELTA:
            outliers += 1
    return (count, total_frames, mean, median, low, high, outliers)


def format_stats(values):
    return "STATS %d %d %d %d %d %d %d" % values


def plan_drill(records, budget):
    items = []
    for rec in records:
        cost = rec.frames // 100 + 1
        items.append((rec.id, cost, rec.score))
    items.sort(key=lambda item: item[0])
    n = len(items)
    width = budget + 1
    values = [[0] * width for _ in range(n + 1)]
    counts = [[0] * width for _ in range(n + 1)]
    for i in range(1, n + 1):
        cost = items[i - 1][1]
        score = items[i - 1][2]
        for cap in range(width):
            best_value = values[i - 1][cap]
            best_count = counts[i - 1][cap]
            if cap >= cost:
                cand_value = values[i - 1][cap - cost] + score
                cand_count = counts[i - 1][cap - cost] + 1
                if cand_value > best_value or (cand_value == best_value and cand_count < best_count):
                    best_value = cand_value
                    best_count = cand_count
            values[i][cap] = best_value
            counts[i][cap] = best_count
    cap = budget
    chosen = []
    for i in range(n, 0, -1):
        cost = items[i - 1][1]
        score = items[i - 1][2]
        if cap < cost:
            continue
        cand_value = values[i - 1][cap - cost] + score
        cand_count = counts[i - 1][cap - cost] + 1
        if cand_value == values[i][cap] and cand_count == counts[i][cap]:
            chosen.append(items[i - 1][0])
            cap -= cost
    chosen.reverse()
    return values[n][budget], chosen


def format_drill(value, chosen):
    if not chosen:
        return "DRILL 0 0 -"
    parts = []
    for rid in chosen:
        parts.append(str(rid))
    return "DRILL %d %d %s" % (value, len(chosen), ",".join(parts))
