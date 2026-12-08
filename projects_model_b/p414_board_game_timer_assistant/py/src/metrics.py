"""Integer statistical rollups and canonical output formatters."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain


def mean(values):
    """Non-negative integer floor mean."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median(values):
    """Lower-middle integer median for even-sized samples."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def percentile(values, num, den):
    """Nearest-rank percentile using a non-negative integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * num) // den
    return ordered[index]


def render_filter(rows):
    """Render a FILTER header plus stable ROW records."""
    lines = ["FILTER count=%d" % len(rows)]
    for timer in rows:
        lines.append("ROW id=%s phase=%s state=%s turns=%d remaining=%d "
                     "alert=%s"
                     % (timer.ident, timer.phase, timer.status, timer.turns,
                        domain.remaining(timer),
                        "yes" if timer.flagged else "no"))
    return lines


def render_rank(rows):
    """Render a RANK header plus one indexed line per timer."""
    lines = ["RANK count=%d" % len(rows)]
    for position, timer in enumerate(rows, 1):
        lines.append("RANK pos=%d id=%s remaining=%d phase=%s"
                     % (position, timer.ident, domain.remaining(timer),
                        timer.phase))
    return lines


def render_stats(items, ticks, rollbacks):
    """Render aggregate counters, mean, median and p90 of used seconds."""
    count = len(items)
    active = paused = finished = alerts = total_turns = 0
    values = []
    for timer in items:
        values.append(timer.used)
        alerts += timer.alerts
        total_turns += timer.total_turns
        if timer.status == domain.ACTIVE:
            active += 1
        elif timer.status == domain.PAUSED:
            paused += 1
        elif timer.status == domain.FINISHED:
            finished += 1
    lines = ["STATS count=%d active=%d paused=%d finished=%d alerts=%d "
             "mean=%d median=%d p90=%d total_turns=%d ticks=%d rollbacks=%d"
             % (count, active, paused, finished, alerts, mean(values),
                median(values), percentile(values, 9, 10), total_turns,
                ticks, rollbacks)]
    return lines
