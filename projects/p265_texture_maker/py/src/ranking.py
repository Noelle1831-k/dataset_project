"""Deterministic multi-key ranking of palette frequencies."""

MAX_RANK = 16


def color_counts(canvas):
    counts = [0] * 256
    for value in canvas.grid:
        counts[value] += 1
    return counts


def collect_pairs(counts):
    pairs = []
    for value in range(256):
        if counts[value] > 0:
            pairs.append({"value": value, "count": counts[value]})
    return pairs


def comes_before(left, right):
    if left["count"] != right["count"]:
        return left["count"] > right["count"]
    return left["value"] < right["value"]


def sort_pairs(pairs):
    for i in range(1, len(pairs)):
        key = pairs[i]
        j = i - 1
        while j >= 0 and not comes_before(pairs[j], key):
            pairs[j + 1] = pairs[j]
            j -= 1
        pairs[j + 1] = key
    return pairs


def top_pairs(canvas, limit):
    pairs = sort_pairs(collect_pairs(color_counts(canvas)))
    if limit < len(pairs):
        return pairs[:limit]
    return pairs


def dominant_value(canvas):
    pairs = top_pairs(canvas, 1)
    if len(pairs) == 0:
        return 0
    return pairs[0]["value"]


def rank_report(canvas, limit):
    pairs = top_pairs(canvas, limit)
    parts = ["RANK", str(len(pairs))]
    for item in pairs:
        parts.append(str(item["value"]))
        parts.append(str(item["count"]))
    return " ".join(parts)
