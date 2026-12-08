"""Predicate filtering, deterministic ordering and top-K selection."""


def order_canvases(canvases):
    """Sort by descending score, then ascending identifier."""
    return sorted(canvases, key=lambda item: (-item.score(), item.ident))


def filter_by_tone(canvases, low, high):
    """Select canvases whose base tone lies in the inclusive range."""
    matches = []
    for canvas in canvases:
        if canvas.tone >= low and canvas.tone <= high:
            matches.append(canvas)
    return order_canvases(matches)


def leaderboard(canvases, limit=3):
    """Return the best patterned canvases using stable tie breaks."""
    eligible = []
    for canvas in canvases:
        if canvas.has_pattern():
            eligible.append(canvas)
    return order_canvases(eligible)[:limit]


def matches_style(canvas, style):
    """Test a style predicate, useful for filter extensions."""
    return canvas.has_pattern() and canvas.pattern.style == style
