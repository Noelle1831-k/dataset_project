"""Predicate filtering, canonical ranking and top-K selection."""


def order_runs(runs):
    """Sort by descending score and then ascending driver name."""
    return sorted(runs, key=lambda run: (-run.score, run.driver))


def filter_runs(runs, car, minimum):
    """Select runs by optional car family and inclusive score floor."""
    selected = []
    for run in runs:
        if car != "all" and run.car != car:
            continue
        if run.score < minimum:
            continue
        selected.append(run)
    return order_runs(selected)


def leaderboard(runs, top):
    """Return at most `top` ranked runs."""
    ordered = order_runs(runs)
    return ordered[:top]


def scan_range(runs, low, high):
    """Inclusive score-band scan used for boundary verification."""
    return [run for run in order_runs(runs) if low <= run.score <= high]
