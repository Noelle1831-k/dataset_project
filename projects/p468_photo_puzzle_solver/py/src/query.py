"""Category filtering, listing and line-oriented result formatting."""

try:
    from . import analytics
    from . import ranking
except ImportError:
    import analytics
    import ranking


def select_category(store, category):
    """Collect puzzle references for one category or the '*' wildcard."""
    chosen = []
    for puzzle in store.all():
        if category == "*" or puzzle.category == category:
            chosen.append(puzzle)
    return chosen


def list_lines(store, category, limit=None):
    """Render a ranked list with stable ranks and a count header."""
    chosen = select_category(store, category)
    ordered = ranking.rank_puzzles(chosen)
    shown = len(ordered)
    if limit is not None:
        shown = min(limit, shown)
    lines = ["LIST %s %d" % (category, shown)]
    for index in range(shown):
        puzzle = ordered[index]
        fixed = analytics.count_fixed(puzzle)
        pct = analytics.completion_pct(puzzle)
        lines.append(
            "ITEM %d %s %d %d %d"
            % (index + 1, puzzle.puzzle_id, pct, fixed, puzzle.n)
        )
    return lines


def find_puzzles_by_prefix(store, prefix):
    """Deterministic prefix scan used by diagnostic queries."""
    result = []
    for puzzle in store.all():
        if puzzle.puzzle_id.startswith(prefix):
            result.append(puzzle)
    return result
