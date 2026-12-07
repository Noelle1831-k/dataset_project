"""Deterministic multi-key ordering helpers."""


def ranked_swaps(candidates):
    return sorted(
        candidates,
        key=lambda item: (
            -item["matches"], item["r1"], item["c1"], item["r2"], item["c2"]
        ),
    )


def best_swap(candidates):
    if not candidates:
        return None
    ordered = ranked_swaps(candidates)
    return ordered[0]


def rank_colors(counts):
    order = list(range(len(counts)))
    order.sort(key=lambda color: (-counts[color], color))
    return order


def top_color(counts):
    order = rank_colors(counts)
    if not order:
        return -1
    return order[0]
