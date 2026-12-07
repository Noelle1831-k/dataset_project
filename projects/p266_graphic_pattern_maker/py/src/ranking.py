"""Deterministic multi-key colour ranking driven by occurrence counts."""

TOP_LIMIT = 3


def histogram(canvas):
    counts = {}
    if canvas is None:
        return counts
    for value in canvas.cells:
        if value == 0:
            continue
        counts[value] = counts.get(value, 0) + 1
    return counts


def rank_colors(counts):
    entries = [(color, count) for color, count in counts.items()]
    entries.sort(key=lambda pair: (-pair[1], pair[0]))
    return entries


def top_colors(counts, limit):
    ranked = rank_colors(counts)
    if limit <= 0:
        return []
    if limit > len(ranked):
        return ranked
    return ranked[:limit]


def rank_line(counts):
    parts = []
    for color, count in top_colors(counts, TOP_LIMIT):
        parts.append("%d:%d" % (color, count))
    if not parts:
        return "RANK none"
    return "RANK " + " ".join(parts)
