"""Engine state container, task indexing and snapshot helpers."""

ACTIVE = "ACTIVE"
DONE = "DONE"
MISSED = "MISSED"


def new_state(capacity):
    """Fresh engine state; the undo log is intentionally outside snapshots."""
    return {
        "capacity": capacity,
        "day": 1,
        "score": 0,
        "used": 0,
        "tasks": [],
    }


def find_task(state, task_id):
    """Linear lookup by identity; returns the task dict or None."""
    for task in state["tasks"]:
        if task["id"] == task_id:
            return task
    return None


def make_task(task_id, prio, minutes, deadline, tag):
    """Building a task always starts with the whole budget unspent."""
    return {
        "id": task_id,
        "prio": prio,
        "minutes": minutes,
        "deadline": deadline,
        "tag": tag,
        "spent": 0,
        "rem": minutes,
        "state": ACTIVE,
    }


def copy_task(task):
    return {
        "id": task["id"],
        "prio": task["prio"],
        "minutes": task["minutes"],
        "deadline": task["deadline"],
        "tag": task["tag"],
        "spent": task["spent"],
        "rem": task["rem"],
        "state": task["state"],
    }


def snapshot(state):
    """Deep, order-preserving copy used by the undo stack."""
    return {
        "capacity": state["capacity"],
        "day": state["day"],
        "score": state["score"],
        "used": state["used"],
        "tasks": [copy_task(task) for task in state["tasks"]],
    }


def restore(state, saved):
    """Overwrite every mutable field in place so references stay valid."""
    state["capacity"] = saved["capacity"]
    state["day"] = saved["day"]
    state["score"] = saved["score"]
    state["used"] = saved["used"]
    state["tasks"] = [copy_task(task) for task in saved["tasks"]]


def active_tasks(state):
    """Only ACTIVE tasks may consume future schedule capacity."""
    out = []
    for task in state["tasks"]:
        if task["state"] == ACTIVE:
            out.append(task)
    return out


def count_state(state, wanted):
    total = 0
    for task in state["tasks"]:
        if task["state"] == wanted:
            total += 1
    return total
