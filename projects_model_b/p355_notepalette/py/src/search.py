"""Predicate filtering, stable multi-key ordering and top-K selection."""
from metrics import palette_stats


def sort_colors(colors):
    """Order swatches by hue, darker luminance first, then hex and note."""
    return sorted(colors, key=lambda c: (c.hue, -c.lum, c.hex, c.note))


def _stat_value(palette, sort_key):
    stats = palette_stats(palette)
    if sort_key == "count":
        return stats["count"]
    if sort_key == "contrast":
        return stats["contrast"]
    return stats["balance"]


def filter_palettes(registry, category, sort_key, limit):
    """Apply a category predicate and deterministic page ordering."""
    candidates = []
    for palette in registry.values():
        if category == "all" or palette.category == category:
            candidates.append(palette)
    if sort_key == "name":
        candidates.sort(key=lambda p: (p.name, p.pid))
    else:
        candidates.sort(key=lambda p: (-_stat_value(p, sort_key), p.pid))
    rows = [(p, palette_stats(p)) for p in candidates[:limit]]
    return len(candidates), rows


def rank_palettes(registry, metric, limit):
    """Rank every palette by a selected metric, breaking ties by id."""
    if metric == "count":
        value_of = lambda p: len(p.colors)
    elif metric == "contrast":
        value_of = lambda p: palette_stats(p)["contrast"]
    else:
        value_of = lambda p: palette_stats(p)["balance"]
    ordered = sorted(registry.values(), key=lambda p: (-value_of(p), p.pid))
    rows = [(p, value_of(p)) for p in ordered[:limit]]
    return len(ordered), rows
