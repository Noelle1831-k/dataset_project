"""Integer-only aggregates, medians, outliers and report rendering."""

from parser import parse_date
from query import select_range


def median_value(values):
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def pick_extreme(records, want_best):
    chosen = records[0]
    for record in records[1:]:
        score = record.score()
        best_score = chosen.score()
        if want_best:
            if score > best_score or (score == best_score
                                      and record.id < chosen.id):
                chosen = record
        else:
            if score < best_score or (score == best_score
                                      and record.id < chosen.id):
                chosen = record
    return chosen


def cmd_stats(state, args):
    if len(args) != 2:
        return ["ERR ARG"]
    start = parse_date(args[0])
    end = parse_date(args[1])
    if start is None or end is None:
        return ["ERR DATE"]
    if start > end:
        return ["ERR RANGE"]
    rows = select_range(state, start, end)
    if not rows:
        return ["STATS 0"]
    count = len(rows)
    total_steps = sum(item.steps for item in rows)
    total_sleep = sum(item.sleep for item in rows)
    total_cal = sum(item.calories for item in rows)
    total_stress = sum(item.stress for item in rows)
    total_score = sum(item.score() for item in rows)
    average_steps = total_steps // count
    average_score = total_score // count
    median_steps = median_value([item.steps for item in rows])
    outliers = sum(1 for item in rows
                   if item.steps * 2 > average_steps * 3)
    best = pick_extreme(rows, True)
    worst = pick_extreme(rows, False)
    lines = ["STATS %d" % count]
    lines.append("TOTAL steps %d" % total_steps)
    lines.append("TOTAL sleep %d" % total_sleep)
    lines.append("TOTAL calories %d" % total_cal)
    lines.append("TOTAL stress %d" % total_stress)
    lines.append("AVG steps %d" % average_steps)
    lines.append("AVG score %d" % average_score)
    lines.append("MEDIAN steps %d" % median_steps)
    lines.append("OUTLIERS steps %d" % outliers)
    lines.append("BEST score %d %d" % (best.id, best.score()))
    lines.append("WORST score %d %d" % (worst.id, worst.score()))
    return lines
