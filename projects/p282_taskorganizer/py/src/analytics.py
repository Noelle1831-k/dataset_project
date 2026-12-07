"""Integer aggregate statistics and report line assembly."""

from ranking import score_of
from store import status_of


def median_value(values):
    ordered = sorted(values)
    if not ordered:
        return 0
    return ordered[len(ordered) // 2]


def best_task(store):
    best = None
    for task in store.sorted_tasks():
        if best is None:
            best = task
            continue
        if score_of(task) > score_of(best):
            best = task
    return best


def stats_lines(store):
    total = store.size()
    open_count = 0
    done_count = 0
    duration_sum = 0
    durations = []
    index = 0
    while index < total:
        task = store.tasks[index]
        durations.append(task["dur"])
        duration_sum += task["dur"]
        if status_of(task) == "done":
            done_count += 1
        else:
            open_count += 1
        index += 1
    average = duration_sum // total if total > 0 else 0
    top = best_task(store)
    top_id = top["id"] if top is not None else "-"
    return [
        "total " + str(total),
        "open " + str(open_count),
        "done " + str(done_count),
        "dur " + str(duration_sum),
        "avg " + str(average),
        "median " + str(median_value(durations)),
        "top " + top_id,
    ]
