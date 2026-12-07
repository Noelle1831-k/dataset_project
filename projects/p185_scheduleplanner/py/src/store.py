"""Task container, identifier lookup and snapshot primitives."""

MAX_TASKS = 256

STATUS_PENDING = 0
STATUS_PLANNED = 1
STATUS_DONE = 2


def make_task(tid, dur, prio, deadline):
    return {
        "id": tid,
        "dur": dur,
        "prio": prio,
        "deadline": deadline,
        "status": STATUS_PENDING,
        "start": -1,
        "end": -1,
        "progress": 0,
    }


def new_store():
    return {"tasks": [], "hist": []}


def find_index(state, tid):
    tasks = state["tasks"]
    index = 0
    while index < len(tasks):
        if tasks[index]["id"] == tid:
            return index
        index += 1
    return -1


def count(state):
    return len(state["tasks"])


def at(state, index):
    return state["tasks"][index]


def append_task(state, task):
    if len(state["tasks"]) >= MAX_TASKS:
        return -1
    state["tasks"].append(task)
    return len(state["tasks"]) - 1


def remove_at(state, index):
    tasks = state["tasks"]
    pos = index
    while pos + 1 < len(tasks):
        tasks[pos] = tasks[pos + 1]
        pos += 1
    tasks.pop()
    return True


def clone_task(task):
    copy = {}
    for key in task:
        copy[key] = task[key]
    return copy


def snapshot(state):
    copies = []
    for task in state["tasks"]:
        copies.append(clone_task(task))
    return copies


def restore(state, snap):
    copies = []
    for task in snap:
        copies.append(clone_task(task))
    state["tasks"] = copies
