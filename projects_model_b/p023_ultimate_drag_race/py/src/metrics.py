"""Statistical rollups over ranked racers plus canonical text formatters."""


def mean_ticks(racers):
    """Non-negative floor average of best elapsed ticks."""
    if not racers:
        return 0
    total = 0
    for racer in racers:
        total += racer.best
    return total // len(racers)


def median_ticks(racers):
    """Lower-middle median, averaging the two centres with floor division."""
    if not racers:
        return 0
    times = sorted(racer.best for racer in racers)
    middle = len(times) // 2
    if len(times) % 2 == 1:
        return times[middle]
    return (times[middle - 1] + times[middle]) // 2


def summary(racers):
    """One-line aggregate header for the leaderboard."""
    return "LEADERBOARD count=%d mean_ticks=%d median_ticks=%d" % (
        len(racers),
        mean_ticks(racers),
        median_ticks(racers),
    )


def rank_lines(racers):
    """Render ordered rank rows with a stable one-based position."""
    lines = []
    for position, racer in enumerate(racers, 1):
        lines.append(
            "RANK %d id=%s best=%d score=%d runs=%d"
            % (position, racer.ident, racer.best, racer.best_score, racer.total_runs)
        )
    return lines
