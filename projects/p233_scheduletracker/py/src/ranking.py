"""Multi-key ranking and greedy interval scheduling."""

from parser import CommandError, check_day, parse_int
from store import task_end


def score_of(task):
    """Integer-only productivity score used by RANK."""
    return task["prio"] * 10 + task["dur"] // 30


def rank_top(store, args):
    """RANK k [day] -> score desc, dur desc, id asc."""
    if len(args) < 1 or len(args) > 2:
        raise CommandError("E_ARG")
    limit = parse_int(args[0])
    if limit < 0:
        raise CommandError("E_DOMAIN")
    day = None
    if len(args) == 2:
        day = check_day(parse_int(args[1]))
    pool = []
    for task_id in store.ids():
        task = store.get(task_id)
        if day is not None and task["day"] != day:
            continue
        pool.append(task)
    pool.sort(key=lambda item: (-score_of(item), -item["dur"], item["id"]))
    emitted = 0
    position = 1
    while emitted < limit and emitted < len(pool):
        task = pool[emitted]
        print("K " + str(position) + " " + task["id"] + " " + str(score_of(task)))
        position += 1
        emitted += 1
    return ["N " + str(emitted)]


def plan_day(store, args):
    """PLAN day: classic earliest-finish greedy interval selection."""
    if len(args) != 1:
        raise CommandError("E_ARG")
    day = check_day(parse_int(args[0]))
    candidates = []
    for task in store.day_tasks(day):
        if task["status"] != "OPEN":
            continue
        candidates.append(task)
    candidates.sort(key=lambda item: (task_end(item), item["start"], item["id"]))
    chosen = []
    last_end = -1
    for task in candidates:
        if task["start"] < last_end:
            continue
        chosen.append(task)
        last_end = task_end(task)
    chosen.sort(key=lambda item: (item["start"], item["id"]))
    lines = []
    total = 0
    for task in chosen:
        lines.append(
            "G " + task["id"] + " " + str(task["start"]) + " " + str(task_end(task))
        )
        total += task["dur"]
    lines.append("P " + str(len(chosen)) + " " + str(total))
    return lines
