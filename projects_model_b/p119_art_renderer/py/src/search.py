"""Predicate selection, multi-key sorting and top-K leaderboard rendering."""
import metrics


def ranked(registry, limit):
    """Live layers ordered by score desc, strokes desc, then id asc."""
    rows = []
    for layer in registry.live_layers():
        rows.append((metrics.score(layer), layer))
    rows.sort(key=lambda row: (-row[0], -row[1].strokes, row[1].id))
    return rows[:limit]


def render_rank(registry, limit):
    """Leaderboard lines plus the aggregate footer over the emitted set."""
    rows = ranked(registry, limit)
    lines = []
    position = 1
    for value, layer in rows:
        lines.append(metrics.format_rank_line(position, layer, value))
        position += 1
    stats = metrics.aggregate([value for value, _ in rows])
    lines.append(metrics.format_rank_footer(stats))
    return lines
