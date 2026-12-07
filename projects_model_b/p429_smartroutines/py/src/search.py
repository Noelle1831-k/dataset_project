"""Predicate filtering, multi-key ranking and top-K leaderboards."""

from domain import DomainError
from lexer import MUSCLES, in_range, parse_enum, parse_int


def filter_exercises(registry, args):
    """FILTER muscle maxmin -> sorted exercise rows."""
    muscle = parse_enum(args[0], MUSCLES)
    if muscle is None:
        raise DomainError("TYPE")
    maxmin, ok = parse_int(args[1])
    if not ok:
        raise DomainError("TYPE")
    if not in_range(maxmin, 1, 120):
        raise DomainError("RANGE")
    return registry.exercises_for(muscle, maxmin)


def leaderboard_rows(registry, args):
    """LEADERBOARD k -> (k, ranked [uid, score, minutes, logs])."""
    k, ok = parse_int(args[0])
    if not ok:
        raise DomainError("TYPE")
    if not in_range(k, 1, 10):
        raise DomainError("RANGE")
    totals = registry.totals_by_user()
    rows = [[uid, cell[0], cell[1], cell[2]] for uid, cell in totals.items()]
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return k, rows[:k]


def focus_muscle(registry, uid):
    """Load-weighted dominant muscle across the user's routines."""
    loads = {}
    for routine in registry.user_routines(uid):
        for ex_id in routine.entries:
            exercise = registry.exercises.get(ex_id)
            if exercise is None:
                continue
            gain = exercise.minutes * exercise.intensity
            loads[exercise.muscle] = loads.get(exercise.muscle, 0) + gain
    if not loads:
        return "none"
    return min(loads, key=lambda muscle: (-loads[muscle], muscle))
