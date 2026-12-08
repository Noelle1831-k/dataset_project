"""Predicate filtering, multi-key sorting and top-K leaderboards."""

from domain import accuracy_bp, mode_label

METRIC_ACCURACY = "ACCURACY"
METRIC_STREAK = "STREAK"
METRIC_ATTEMPTS = "ATTEMPTS"
METRIC_NAMES = (METRIC_ACCURACY, METRIC_STREAK, METRIC_ATTEMPTS)


def matches(exercise, mode, min_level, max_level):
    """Mode + inclusive level-window predicate."""
    if exercise.level < min_level or exercise.level > max_level:
        return False
    if mode == "ALL":
        return True
    return mode_label(exercise.mode) == mode


def filter_exercises(registry, mode, min_level, max_level):
    """Select matching exercises ordered by id ascending."""
    hits = []
    for eid in registry.sorted_ids():
        exercise = registry.get(eid)
        if exercise is not None and matches(exercise, mode, min_level, max_level):
            hits.append(exercise)
    return hits


def metric_value(exercise, by):
    if by == METRIC_STREAK:
        return exercise.best_streak
    if by == METRIC_ATTEMPTS:
        return exercise.attempts
    return accuracy_bp(exercise.correct, exercise.attempts)


def leaderboard(registry, k, by):
    """Rank by metric desc, accuracy desc, attempts desc, id asc."""
    rows = []
    for eid in registry.sorted_ids():
        exercise = registry.get(eid)
        if exercise is None:
            continue
        rows.append((metric_value(exercise, by), accuracy_bp(exercise.correct,
                                                             exercise.attempts),
                     exercise.attempts, eid))
    rows.sort(key=lambda row: (-row[0], -row[1], -row[2], row[3]))
    return rows[:k]
