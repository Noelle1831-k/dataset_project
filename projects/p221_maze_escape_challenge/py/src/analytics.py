"""Integer-only aggregate statistics over completed escape runs."""


def stats_line(game):
    runs = game.runs
    total_ticks = sum(run.ticks for run in runs)
    total_moves = sum(run.moves for run in runs)
    best_ticks = 0
    worst_ticks = 0
    levels = set()
    for run in runs:
        levels.add(run.level)
        if best_ticks == 0 or run.ticks < best_ticks:
            best_ticks = run.ticks
        if run.ticks > worst_ticks:
            worst_ticks = run.ticks
    average = total_ticks // len(runs) if len(runs) > 0 else 0
    return "STATS runs=%d completed_levels=%d total_ticks=%d total_moves=%d avg_ticks=%d best_ticks=%d worst_ticks=%d" % (
        len(runs),
        len(levels),
        total_ticks,
        total_moves,
        average,
        best_ticks,
        worst_ticks,
    )
