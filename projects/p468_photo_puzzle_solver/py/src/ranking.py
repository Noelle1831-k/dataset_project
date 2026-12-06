"""Deterministic multi-key ranking with stable identifier tie-breaking."""

try:
    from . import analytics
except ImportError:
    import analytics


def rank_key(puzzle):
    """Sort ascending by negated quality fields, then ascending id."""
    pct = analytics.completion_pct(puzzle)
    fixed = analytics.count_fixed(puzzle)
    return (-pct, -fixed, puzzle.puzzle_id)


def rank_puzzles(puzzles):
    ordered = list(puzzles)
    ordered.sort(key=rank_key)
    return ordered


def top_k(puzzles, limit):
    """Return at most limit entries without mutating the source collection."""
    if limit <= 0:
        return []
    ordered = rank_puzzles(puzzles)
    return ordered[:limit]


def rank_position(puzzles, puzzle_id):
    """One-based rank of an id, or zero when it is absent."""
    ordered = rank_puzzles(puzzles)
    for index, puzzle in enumerate(ordered):
        if puzzle.puzzle_id == puzzle_id:
            return index + 1
    return 0
