"""Integer-only portfolio analytics and score calculation."""

from store import DONE, OPEN, OVERDUE


def median_effort(efforts):
    if len(efforts) == 0:
        return 0
    values = sorted(efforts)
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def report_stats(store):
    total = store.count()
    done = 0
    open_count = 0
    overdue = 0
    effort_sum = 0
    progress_sum = 0
    priority_sum = 0
    on_time = 0
    efforts = []
    for task in store.tasks.values():
        status = task.status(store.today)
        if status == DONE:
            done += 1
            if task.done_day <= task.deadline:
                on_time += 1
        elif status == OPEN:
            open_count += 1
        else:
            overdue += 1
        effort_sum += task.effort
        progress_sum += task.progress
        priority_sum += task.priority
        efforts.append(task.effort)
    if total == 0 or effort_sum == 0:
        completion = 0
    else:
        completion = (progress_sum * 10000) // effort_sum
    med = median_effort(efforts)
    score = done * 500 + on_time * 300 + priority_sum * 10 - overdue * 200
    return ["STATS %d %d %d %d %d %d %d %d %d" % (
        total, open_count, done, overdue, effort_sum, progress_sum,
        completion, med, score)]
