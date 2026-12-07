"""Integer aggregate statistics and deterministic report formatting."""


def _subset(store, category):
    if category == "*":
        return store
    return [item for item in store if item["category"] == category]


def _median(sorted_values):
    count = len(sorted_values)
    if count == 0:
        return 0
    mid = count // 2
    if count % 2 == 1:
        return sorted_values[mid]
    return (sorted_values[mid - 1] + sorted_values[mid]) // 2


def build_stats(store, category):
    """Return a stable, line-oriented report for the selected category."""
    items = _subset(store, category)
    count = len(items)
    total = 0
    favorites = 0
    tag_total = 0
    categories = {}
    strengths = []
    for item in items:
        value = item["strength"]
        total += value
        strengths.append(value)
        favorites += item["favorite"]
        tag_total += len(item["tags"])
        categories[item["category"]] = categories.get(item["category"], 0) + 1
    strengths.sort()
    mean = total // count if count > 0 else 0
    top_name, top_count = "NONE", 0
    for name in sorted(categories.keys()):
        if categories[name] > top_count:
            top_name, top_count = name, categories[name]
    return [
        "COUNT %d" % count,
        "TOTAL_STRENGTH %d" % total,
        "MEAN_STRENGTH %d" % mean,
        "MEDIAN_STRENGTH %d" % _median(strengths),
        "MIN_STRENGTH %d" % (strengths[0] if count > 0 else 0),
        "MAX_STRENGTH %d" % (strengths[-1] if count > 0 else 0),
        "FAVORITES %d" % favorites,
        "TAG_TOTAL %d" % tag_total,
        "CATEGORIES %d" % len(categories),
        "TOP_CATEGORY %s %d" % (top_name, top_count),
    ]
