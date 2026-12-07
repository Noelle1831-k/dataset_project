"""Aggregate statistics: integer mean / median, maximum and grade histogram."""

import parser
import mutations

GRADES = ("SIMPLE", "LOW", "MEDIUM", "HIGH", "CRITICAL")


def mean_of(values):
    if len(values) == 0:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def grade_counts(items):
    """Histogram ordered SIMPLE, LOW, MEDIUM, HIGH, CRITICAL."""
    buckets = [0, 0, 0, 0, 0]
    for item in items:
        grade = mutations.grade_of(mutations.score_of(item))
        pos = GRADES.index(grade)
        buckets[pos] += 1
    return buckets


def peak_item(items):
    """Highest score; ties resolved by the smallest id."""
    best = None
    best_score = -1
    for item in items:
        score = mutations.score_of(item)
        if score > best_score:
            best_score = score
            best = item
    return best, best_score


def run_stats(store, tokens):
    if len(tokens) != 1:
        return ["ERR BAD_ARGS"]
    items = store.items_sorted()
    scores = []
    for item in items:
        scores.append(mutations.score_of(item))
    best, best_score = peak_item(items)
    buckets = grade_counts(items)
    lines = ["STATS %d" % len(items)]
    lines.append("AVG %d" % mean_of(scores))
    lines.append("MEDIAN %d" % median_of(scores))
    if best is None:
        lines.append("MAX 0 -")
    else:
        lines.append("MAX %d %s" % (best_score, best.id))
    lines.append("GCOUNT %d %d %d %d %d" % (buckets[0], buckets[1], buckets[2],
                                            buckets[3], buckets[4]))
    return lines
