"""Predicate filtering and stable multi-key leaderboard ordering."""


def rank_key(item):
    """Canonical leaderboard key: revenue descending, id ascending."""
    return (-item.revenue, item.source_id)


def in_range(item, low, high):
    """Inclusive integer range predicate shared by scans."""
    return low <= item.revenue <= high


def filter_sources(sources, category, low, high):
    """Select inclusive revenue range and optional category."""
    rows = [item for item in sources
            if in_range(item, low, high)
            and (category is None or item.category == category)]
    return sorted(rows, key=rank_key)


def top_rows(sources, limit):
    """Return at most limit rows under the canonical ranking order."""
    rows = sorted(sources, key=rank_key)
    if limit <= 0:
        return []
    return rows[:limit]


def by_category(sources, category):
    """Small lookup helper reused by filters and reports."""
    return [item for item in sources if item.category == category]
