"""Compatibility filtering, deterministic ranking, and top-K leaderboards."""

from domain import GOAL_WEIGHTS, MUSCLE_ORDER, is_compatible


def exercise_score(profile, exercise):
    """Score a compatible movement using goal, readiness, and equipment."""
    weight = GOAL_WEIGHTS[profile.goal][exercise.muscle]
    level_gap = abs(profile.level - exercise.level)
    score = 100 + weight + exercise.intensity * 15 + (5 - level_gap) * 10
    if exercise.equipment == "none":
        score += 5
    elif exercise.equipment == profile.equipment:
        score += 15
    return score


def candidates(registry, profile):
    """Return all compatible exercises ranked by the canonical tie-break."""
    eligible = [ex for ex in registry.exercises.values()
                if is_compatible(profile, ex)]
    ranked = sorted(eligible, key=lambda ex: (
        -exercise_score(profile, ex), -ex.intensity, ex.minutes, ex.ex))
    return [(ex, exercise_score(profile, ex)) for ex in ranked]


def build_plan(registry, profile):
    """Greedily fill the minute budget with varied, high-scoring exercises."""
    selected = []
    muscle_counts = {}
    remaining = profile.minutes
    for exercise, score in candidates(registry, profile):
        if len(selected) >= 6 or exercise.minutes > remaining:
            continue
        if muscle_counts.get(exercise.muscle, 0) >= 2:
            continue
        selected.append((exercise, score))
        muscle_counts[exercise.muscle] = muscle_counts.get(exercise.muscle, 0) + 1
        remaining -= exercise.minutes
    total_score = sum(score for _, score in selected)
    total_minutes = sum(ex.minutes for ex, _ in selected)
    items = [(slot, exercise, score)
             for slot, (exercise, score) in enumerate(selected, start=1)]
    return items, total_minutes, total_score


def _metric_value(profile, metric):
    """Read one cumulative leaderboard metric."""
    if metric == "points":
        return profile.points
    if metric == "minutes":
        return profile.total_minutes
    return profile.sessions


def leaderboard(registry, metric, limit):
    """Rank profiles by metric descending, then identifier ascending."""
    ordered = sorted(registry.profiles.values(),
                     key=lambda p: (-_metric_value(p, metric), p.user))
    rows = [(position, profile, _metric_value(profile, metric))
            for position, profile in enumerate(ordered[:limit], start=1)]
    return rows
