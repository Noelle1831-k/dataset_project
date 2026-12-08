"""Predicate scans, multi-key color ranking, and integer percentiles."""


def select_color_cells(repository, color):
    """Scan the repository and return sorted coordinates for one color."""
    return repository.cells_for_color(color)


def rank_colors(counts):
    """Rank palette entries by descending occupancy then ascending color."""
    pairs = [(color, counts[color]) for color in range(len(counts))]
    pairs.sort(key=lambda pair: (-pair[1], pair[0]))
    return pairs


def format_ranking(pairs, limit):
    """Render the leading ranked color/count tokens."""
    chosen = pairs[:limit]
    return ",".join("{}:{}".format(color, count) for color, count in chosen)


def nearest_percentile(values, percent):
    """Return a nearest-rank integer percentile from sorted values."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percent) // 100
    return ordered[index]


def median_value(values):
    """Return an integer lower-middle median for a count distribution."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2
