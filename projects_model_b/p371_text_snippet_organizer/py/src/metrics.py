"""Integer statistical rollups and deterministic report formatting."""

from lexer import parse_int, require_keys


def percentile(sorted_values, percent):
    """Nearest-rank percentile with zero for an empty population."""
    if not sorted_values:
        return 0
    rank = (percent * len(sorted_values) + 99) // 100
    index = max(0, rank - 1)
    return sorted_values[index]


def tag_rollup(items):
    """Return unique tag count and the lexicographically stable leading tag."""
    counts = {}
    for item in items:
        for tag in item.tags:
            counts[tag] = counts.get(tag, 0) + 1
    if not counts:
        return 0, "-", 0
    winner = min(counts, key=lambda tag: (-counts[tag], tag))
    return len(counts), winner, counts[winner]


def build_report(items, args):
    """Aggregate live records and render the fixed five-line report."""
    require_keys(args, (), ("top",))
    top_n = parse_int(args, "top", 3, 0, 20)
    scores = sorted(item.score for item in items)
    count = len(items)
    chars = sum(len(item.body) for item in items)
    mean = sum(scores) // count if count else 0
    p25 = percentile(scores, 25)
    p50 = percentile(scores, 50)
    p75 = percentile(scores, 75)
    p90 = percentile(scores, 90)
    unique, winner, winner_count = tag_rollup(items)
    outliers = sum(1 for value in scores if value > mean * 2)
    ranked = sorted(items, key=lambda item: (-item.score, item.id))[:top_n]
    leader = ",".join("%s:%d" % (item.id, item.score) for item in ranked) or "-"
    return [
        "STATS count=%d chars=%d mean=%d median=%d" % (count, chars, mean, p50),
        "PERCENTILES p25=%d p50=%d p75=%d p90=%d" % (p25, p50, p75, p90),
        "TAGSTAT unique=%d top=%s:%d" % (unique, winner, winner_count),
        "OUTLIERS %d" % outliers,
        "TOP %s" % leader,
    ]
