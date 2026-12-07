"""Predicate filtering, stable ordering and top-K leaderboard selection."""

from domain import STATUSES
from lexer import ensure_keys, parse_enum, parse_int

SORT_FIELDS = ("id", "score", "level", "lines", "status")


def _sort_value(run, field):
    if field == "score":
        return run.score
    if field == "level":
        return run.level
    if field == "lines":
        return run.lines
    if field == "status":
        return run.status
    return run.run_id


def query_runs(registry, args):
    """Filter runs, apply stable order, and render canonical RUN records."""
    ensure_keys(args, ("level", "status", "min_score", "sort", "order", "limit"))
    level = parse_int(args, "level", low=1, high=5)
    status = parse_enum(args, "status", STATUSES)
    min_score = parse_int(args, "min_score", low=0)
    sort = parse_enum(args, "sort", SORT_FIELDS, default="id")
    order = parse_enum(args, "order", ("asc", "desc"), default="asc")
    limit = parse_int(args, "limit", default=50, low=1, high=50)
    selected = []
    for run in registry.ordered():
        if level is not None and run.level != level:
            continue
        if status is not None and run.status != status:
            continue
        if min_score is not None and run.score < min_score:
            continue
        selected.append(run)
    selected.sort(key=lambda run: run.run_id)
    selected.sort(key=lambda run: _sort_value(run, sort), reverse=(order == "desc"))
    lines = []
    for run in selected[:limit]:
        lines.append("RUN id=%d level=%d status=%s score=%d lines=%d moves=%d target=%d" %
                     (run.run_id, run.level, run.status, run.score,
                      run.lines, run.moves, run.target))
    lines.append("END count=%d total=%d" % (len(selected[:limit]), registry.total()))
    return lines


def leaderboard(registry, level=None, limit=3):
    """Order eligible finished runs by score, lines, then ascending id."""
    candidates = []
    for run in registry.ordered():
        if level is not None and run.level != level:
            continue
        if run.status == "active":
            continue
        candidates.append(run)
    candidates.sort(key=lambda run: run.run_id)
    candidates.sort(key=lambda run: (run.score, run.lines), reverse=True)
    return candidates[:limit]
