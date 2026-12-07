"""Statistical rollups and canonical output formatting."""

from domain import idiv, score_of


def median_of(values):
    """Lower-middle median for odd counts, truncated mean for even counts."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return idiv(ordered[mid - 1] + ordered[mid], 2)


def percentile_nearest(ordered, percent):
    """Nearest-rank percentile index over an already ascending list."""
    size = len(ordered)
    if size == 0:
        return 0
    index = idiv(percent * size + 99, 100) - 1
    if index < 0:
        index = 0
    if index >= size:
        index = size - 1
    return ordered[index]


def summarise(registry):
    """Build the STATS line for the current registry contents."""
    if registry.is_empty():
        return [], "EMPTY"
    scores = [score_of(preset) for preset in registry.sorted_presets()]
    ordered = sorted(scores)
    total = 0
    for value in ordered:
        total += value
    count = len(ordered)
    mean = idiv(total, count)
    median = median_of(ordered)
    p95 = percentile_nearest(ordered, 95)
    line = "STATS count=%d mean=%d median=%d p95=%d min=%d max=%d"
    return [line % (count, mean, median, p95, ordered[0], ordered[count - 1])], None


def format_match(preset):
    """Canonical MATCH row renderer."""
    return "MATCH id=%s score=%d" % (preset["id"], score_of(preset))


def format_error(code):
    """Canonical error renderer."""
    return "ERR %s" % code
