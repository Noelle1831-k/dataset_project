"""Aggregate statistics: totals, floored mean, integer median, modal tonic."""

from parser import ROOT_MIN, ROOT_MAX


def compute_stats(store):
    """Return the stat tuple, or the empty-state sentinel when nothing exists."""
    scales = store.all_sorted()
    count = len(scales)
    if count == 0:
        return (0, 0, 0, 0, 0, -1, 0)
    degrees_total = 0
    span_sum = 0
    spans = []
    root_counts = {}
    for scale in scales:
        degrees_total += len(scale.pattern)
        span = scale.pattern[-1]
        span_sum += span
        spans.append(span)
        tally = root_counts.get(scale.root, 0)
        root_counts[scale.root] = tally + 1
    span_mean = span_sum // count
    spans.sort()
    if count % 2 == 1:
        median = spans[count // 2]
    else:
        median = (spans[count // 2 - 1] + spans[count // 2]) // 2
    top_root = -1
    best_count = 0
    for root in range(ROOT_MIN, ROOT_MAX + 1):
        tally = root_counts.get(root, 0)
        if tally > best_count:
            best_count = tally
            top_root = root
    top_span = spans[count - 1]
    return (count, degrees_total, span_sum, span_mean, median, top_root, top_span)


def cmd_stats(store, tokens):
    if len(tokens) != 1:
        return "ERR ARG"
    values = compute_stats(store)
    pieces = ["STATS"]
    for value in values:
        pieces.append(str(value))
    return " ".join(pieces)
