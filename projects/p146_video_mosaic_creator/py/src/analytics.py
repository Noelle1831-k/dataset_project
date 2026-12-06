"""Aggregate statistics and one-line report formatting."""

from parser import CommandError
import ranking


def median_value(values):
    """Lower-middle for odd sizes and floor of the pair for even sizes."""
    size = len(values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def stats_report(store, pid):
    """Compute integer-only totals, mean, median, and coverage."""
    project = store.project(pid)
    if project is None:
        raise CommandError("NOT_FOUND")
    clips = store.project_clips(pid)
    raw_total = 0
    eff_total = 0
    for clip in clips:
        raw_total += clip["duration_ms"]
        eff_total += ranking.effective_ms(clip)
    values = sorted(ranking.effective_ms(clip) for clip in clips)
    count = len(clips)
    mean = eff_total // count if count > 0 else 0
    median = median_value(values)
    minimum = values[0] if count > 0 else 0
    maximum = values[-1] if count > 0 else 0
    coverage = count * 10000 // store.cell_count(project)
    return (
        "STATS %s clips=%d raw=%d eff=%d mean=%d median=%d "
        "min=%d max=%d coverage=%d"
        % (pid, count, raw_total, eff_total, mean, median, minimum, maximum, coverage)
    )
