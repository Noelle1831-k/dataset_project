"""Undo journal storing compact inverse state transitions."""

from store import clone_task, find_emp, find_task, insert_task, push_history, remove_emp, remove_task


def record_emp_add(store, emp):
    """Undo for ADD removes the newly created employee."""
    copy = {"id": emp["id"], "name": emp["name"], "skill": emp["skill"], "capacity": emp["capacity"]}
    push_history(store, {"kind": "del_emp", "emp": copy})


def record_task_add(store, task):
    """Undo for TASK removes the pending task."""
    push_history(store, {"kind": "del_task", "task": clone_task(task)})


def record_task_change(store, task):
    """Undo for assignment/status changes restores the prior task record."""
    push_history(store, {"kind": "restore_task", "task": clone_task(task)})


def record_task_delete(store, task):
    """Undo for DELETE reinserts the removed task."""
    push_history(store, {"kind": "restore_task", "task": clone_task(task)})


def undo_last(store):
    """Roll back one mutation and return a single protocol response."""
    if len(store["history"]) == 0:
        return ["ERR EMPTY"]
    record = store["history"].pop()
    kind = record["kind"]
    if kind == "del_emp":
        index = find_emp(store, record["emp"]["id"])
        if index >= 0:
            remove_emp(store, record["emp"]["id"])
    elif kind == "del_task":
        index = find_task(store, record["task"]["id"])
        if index >= 0:
            remove_task(store, record["task"]["id"])
    elif kind == "restore_task":
        task = record["task"]
        index = find_task(store, task["id"])
        if index >= 0:
            store["tasks"][index] = clone_task(task)
        else:
            insert_task(store, clone_task(task))
    return ["OK UNDO"]
