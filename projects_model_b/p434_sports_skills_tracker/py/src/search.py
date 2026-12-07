"""Predicate filtering, multi-key sorting, and top-K leaderboards."""

from metrics import mastery_bp, render_board, render_filter


def filter_records(records, sport=None, level=None, minimum=None, order="mastery"):
    """Select records by optional predicates and a stable ordering."""
    selected = []
    for record in records:
        if sport is not None and record.sport != sport:
            continue
        if level is not None and record.level != level:
            continue
        if minimum is not None and mastery_bp(record) < minimum:
            continue
        selected.append(record)
    if order == "id":
        selected.sort(key=lambda record: record.sid)
    elif order == "reps":
        selected.sort(key=lambda record: (-record.reps, record.sid))
    else:
        selected.sort(key=lambda record: (-mastery_bp(record), record.sid))
    return selected


def leaderboard_records(records, limit):
    """Rank by mastery, best, reps, then identifier."""
    ordered = sorted(records, key=lambda record: (
        -mastery_bp(record), -record.best, -record.reps, record.sid))
    return ordered[:limit]


def render_filtered(records, sport=None, level=None, minimum=None, order="mastery"):
    rows = filter_records(records, sport, level, minimum, order)
    return render_filter(rows)


def render_leaderboard(records, limit):
    rows = leaderboard_records(records, limit)
    return render_board(rows)
