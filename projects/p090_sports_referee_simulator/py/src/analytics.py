"""Integer-only aggregate statistics over the effective play log."""

from store import play_points


def median_value(ordered):
    count = len(ordered)
    if count == 0:
        return 0
    mid = count // 2
    if count % 2 == 1:
        return ordered[mid]
    return ordered[mid - 1]


def stats_lines(match):
    plays = match["plays"]
    points = play_points(match)
    fouls = match["fouls"]
    ordered = sorted(match["play_log"])
    peak = ordered[-1] if len(ordered) > 0 else 0
    mean = points // plays if plays > 0 else 0
    median = median_value(ordered)
    denom = plays + fouls
    rate = (fouls * 10000) // denom if denom > 0 else 0
    line = "STATS plays=%d points=%d fouls=%d mean=%d median=%d max=%d foul_bps=%d" % (
        plays, points, fouls, mean, median, peak, rate)
    return [line]
