"""Predicates and deterministic task ordering used by planning."""


def is_pending(task):
    return task["status"] == 0


def is_done(task):
    return task["status"] == 1


def is_scheduled(task):
    return task["status"] == 0 and task["start"] >= 0


def pending_tasks(state):
    result = []
    for task in state["tasks"]:
        if is_pending(task):
            result.append(task)
    return result


def done_tasks(state):
    result = []
    for task in state["tasks"]:
        if is_done(task):
            result.append(task)
    return result


def schedule_key(task):
    return (-task["priority"], task["deadline"], task["id"])


def schedule_order(state):
    tasks = pending_tasks(state)
    tasks.sort(key=schedule_key)
    return tasks


def count_scheduled(state):
    total = 0
    for task in state["tasks"]:
        if is_scheduled(task):
            total += 1
    return total


def by_id_order(state):
    tasks = list(state["tasks"])
    tasks.sort(key=lambda task: task["id"])
    return tasks
