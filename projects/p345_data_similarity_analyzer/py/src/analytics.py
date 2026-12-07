"""Integer-only similarity metrics and aggregate dataset statistics."""

from math import isqrt


def _intersection(left, right):
    inter = 0
    for token in left:
        if token in right:
            inter += 1
    return inter


def sim_score(left, right, metric):
    """Score two datasets in basis points; exact integer arithmetic only."""
    left_counts = left.token_counts()
    right_counts = right.token_counts()
    inter = _intersection(left_counts, right_counts)
    if metric == "jaccard":
        union = len(left_counts) + len(right_counts) - inter
        if union == 0:
            return 0
        return (10000 * inter) // union
    if metric == "dice":
        total = len(left_counts) + len(right_counts)
        if total == 0:
            return 0
        return (20000 * inter) // total
    if metric == "cosine":
        dot = 0
        left_norm = 0
        right_norm = 0
        for token in left_counts:
            left_norm += left_counts[token] * left_counts[token]
            if token in right_counts:
                dot += left_counts[token] * right_counts[token]
        for token in right_counts:
            right_norm += right_counts[token] * right_counts[token]
        if left_norm == 0 or right_norm == 0 or dot == 0:
            return 0
        numerator = 10000 * dot
        return isqrt((numerator * numerator) // (left_norm * right_norm))
    return 0


def build_stats(store):
    """Aggregate counts, integer mean, upper median, extremes and empties."""
    sizes = []
    global_tokens = set()
    token_total = 0
    empty = 0
    for ds_id in store.sorted_ids():
        dataset = store.get(ds_id)
        size = dataset.total()
        sizes.append(size)
        token_total += size
        if size == 0:
            empty += 1
        for token in dataset.tokens:
            global_tokens.add(token)
    if len(sizes) == 0:
        return ["STATS 0 0 0 0 0 0 0 0"]
    sizes.sort()
    middle = sizes[len(sizes) // 2]
    return [
        "STATS %d %d %d %d %d %d %d %d"
        % (
            len(sizes),
            token_total,
            len(global_tokens),
            token_total // len(sizes),
            middle,
            sizes[-1],
            sizes[0],
            empty,
        )
    ]
