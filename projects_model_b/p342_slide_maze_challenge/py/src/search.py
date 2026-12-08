"""Predicate filtering and deterministic multi-key leaderboard ranking."""


def passes_filter(row, minimum, maximum):
    """Check an inclusive score range."""
    return minimum <= row["score"] <= maximum


def rank_key(row):
    """Higher score first; then fewer ticks, id, and stable run order."""
    return (-row["score"], row["ticks"], row["id"], row["run"])


def filter_and_rank(records, top, minimum=0, maximum=1000000):
    """Scan, filter, sort, and return the requested top-K slice."""
    matched = []
    for row in records:
        if passes_filter(row, minimum, maximum):
            matched.append(row)
    matched.sort(key=rank_key)
    return matched[:top]


def scan_levels(levels, minimum_stars):
    """Return level ids meeting a star threshold, sorted canonically."""
    found = []
    for level_id, level in levels.items():
        if level.star_count() >= minimum_stars:
            found.append(level_id)
    return sorted(found)
