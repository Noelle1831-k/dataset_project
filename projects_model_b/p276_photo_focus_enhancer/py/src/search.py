"""Predicate filtering, inclusive range scans and top-K leaderboards."""

from metrics import analyze, render_row


def collect(registry, key, low, high):
    """Range scan producing (metric, id, stats) rows for sampled assets."""
    rows = []
    for asset in registry.items():
        if not asset.has_samples():
            continue
        stats = analyze(asset.samples, asset.base, asset.intensity)
        value = stats[key]
        if value < low or value > high:
            continue
        rows.append((value, asset.ident, stats))
    return rows


def order_rows(rows, direction):
    """Sort by metric then id; descending inverts only the metric key."""
    descending = direction == "desc"
    rows.sort(key=lambda row: ((-row[0] if descending else row[0]), row[1]))
    return rows


def top_k(rows, limit):
    """Apply an optional trailing cap; zero means keep every row."""
    if limit <= 0:
        return rows
    return rows[:limit]


def render_rows(registry, rows):
    """Render leaderboard rows through the shared formatter."""
    lines = []
    for _, ident, stats in rows:
        asset = registry.find(ident)
        if asset is None:
            continue
        lines.append(render_row(asset, stats))
    return lines
