"""Filtering, deterministic ordering, and leaderboard selection."""
from domain import shape_line


def filter_by_kind(repo, kind, limit=None):
    """Return the match count and id-ordered matching layer lines."""
    matches = []
    for shape in repo.all_shapes():
        if shape.kind == kind:
            matches.append(shape)
    total = len(matches)
    if limit is not None:
        matches = matches[:limit]
    return (total, [shape_line(shape) for shape in matches])


def leaderboard(repo, count):
    """Select top layers by area, fill, then ascending id."""
    ordered = sorted(repo.all_shapes(), key=lambda s: (-s.area, -s.fill, s.id))
    selected = ordered[:count]
    lines = []
    rank = 1
    for shape in selected:
        lines.append("RANK %d id=%d area=%d fill=%d" %
                     (rank, shape.id, shape.area, shape.fill))
        rank += 1
    return (len(selected), lines)
