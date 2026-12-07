"""Undo stack holding inverse actions, replayed in LIFO order."""

import store as store_mod

HISTORY_LIMIT = 500


def record(state, entry):
    stack = state["history"]
    stack.append(entry)
    capped = False
    while len(stack) > HISTORY_LIMIT:
        stack.pop(0)
        state["dropped"] += 1
        capped = True
    return capped


def depth(state):
    return len(state["history"])


def undo(state):
    stack = state["history"]
    if len(stack) == 0:
        return "ERR EMPTY"
    entry = stack.pop()
    kind = entry[0]
    task_id = entry[1]
    if kind == "ADD":
        index = store_mod.find_index(state, task_id)
        if index >= 0:
            store_mod.remove_at(state, index)
        return "OK UNDO ADD %d" % task_id
    if kind == "UPDATE":
        task = store_mod.find_task(state, task_id)
        if task is not None:
            task["priority"] = entry[2]
            task["deadline"] = entry[3]
            task["effort"] = entry[4]
        return "OK UNDO UPDATE %d" % task_id
    if kind == "ASSIGN":
        task = store_mod.find_task(state, task_id)
        if task is not None:
            task["assignee"] = entry[2]
        return "OK UNDO ASSIGN %d" % task_id
    if kind == "PROGRESS":
        task = store_mod.find_task(state, task_id)
        if task is not None:
            task["progress"] = entry[2]
        return "OK UNDO PROGRESS %d" % task_id
    if kind == "DEL":
        if store_mod.find_task(state, task_id) is None:
            store_mod.restore(state, entry[2])
        return "OK UNDO DEL %d" % task_id
    return "ERR SYNTAX"
