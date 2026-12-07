"""Predicate scans, multi-key ranking and top-K leaderboard selection."""

import metrics


def filter_runs(runs, predicate):
    """Return runs satisfying a caller-supplied domain predicate."""
    return [run for run in runs if predicate(run)]


def scan_range(runs, low_steps, high_steps):
    """Include runs whose step count is inside an inclusive range."""
    if low_steps > high_steps:
        return []
    return [run for run in runs if low_steps <= run.steps <= high_steps]


def by_status(runs, status):
    """Collect all runs currently in one lifecycle status."""
    return [run for run in runs if run.status == status]


def count_with_steps(runs, minimum):
    """Count runs meeting an inclusive step threshold."""
    return len([run for run in runs if run.steps >= minimum])


def rank_runs(runs, limit=3):
    """Sort by score descending, steps ascending, then numeric run id."""
    scored = [(metrics.score_run(run), run) for run in runs]
    scored.sort(key=lambda pair: (-pair[0], pair[1].steps, pair[1].run_id))
    if limit <= 0:
        return []
    return scored[:limit]
