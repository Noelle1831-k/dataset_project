"""Integer-only aggregate statistics and report line formatting."""

from query import collect_tasks, open_candidates, totals
from ranking import pick_within, rank_tasks, sort_for_plan


def median_int(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def format_stats(state):
    agg = totals(state)
    pct = 0
    if agg['total_dur'] > 0:
        pct = agg['total_done'] * 100 // agg['total_dur']
    avg = 0
    if agg['count'] > 0:
        avg = agg['total_done'] // agg['count']
    median = median_int(agg['durations'])
    return 'STATS %d %d %d %d %d %d %d %d %d %d %d' % (
        agg['count'], agg['done'], agg['open'], agg['total_dur'],
        agg['total_done'], pct, avg, median, agg['habits'],
        agg['habit_sum'], agg['best_streak'])


def format_plan(state, budget):
    rows = sort_for_plan(open_candidates(state))
    placed, skipped, used = pick_within(rows, budget)
    lines = ['PLAN %d %d %d' % (len(placed), used, budget - used)]
    for task_id, cursor, left in placed:
        lines.append('T %s %d %d' % (task_id, cursor, left))
    for task_id, left in skipped:
        lines.append('S %s %d' % (task_id, left))
    return '\n'.join(lines)


def format_top(state, limit):
    rows = rank_tasks(collect_tasks(state, None))
    total = len(rows)
    shown = total if total < limit else limit
    lines = ['TOP %d' % shown]
    for index in range(shown):
        task_id = rows[index][0]
        task = rows[index][1]
        pct = task['done'] * 100 // task['dur']
        lines.append('%d %s %d %d %d %d' % (
            index + 1, task_id, task['prio'], task['done'], task['dur'], pct))
    return '\n'.join(lines)
