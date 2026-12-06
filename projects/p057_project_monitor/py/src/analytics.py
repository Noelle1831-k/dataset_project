"""Portfolio-wide aggregates and one-line report formatting."""

import query


def average_progress(state):
    """Integer mean of progress permille across live projects."""
    count = state.live_count()
    if count == 0:
        return 0
    return query.progress_total(state) // count


def stats(state):
    """Collect every aggregate reported by the STATS command."""
    total = state.live_count()
    active, done, late = query.status_counts(state)
    return {
        "projects": total,
        "active": active,
        "done": done,
        "late": late,
        "avg_progress": average_progress(state),
        "total_spent": query.spent_total(state),
        "budget_left": query.budget_left(state),
    }


def stats_line(state):
    """Render the STATS report line."""
    row = stats(state)
    return (
        "STATS projects={projects} active={active} done={done} late={late} "
        "avg_progress={avg_progress} total_spent={total_spent} "
        "budget_left={budget_left}"
    ).format(**row)


def completion_rate(state):
    """Done projects as an integer percentage of the live portfolio."""
    total = state.live_count()
    if total == 0:
        return 0
    _, done, _ = query.status_counts(state)
    return (done * 100) // total
