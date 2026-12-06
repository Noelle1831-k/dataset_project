"""Undo stack: action recording plus inverse state replay."""

import store


def record(db, entry):
    db["history"].append(entry)
    while len(db["history"]) > store.MAX_HISTORY:
        db["history"].pop(0)


def history_size(db):
    return len(db["history"])


def projected_count(db, count):
    """Count that results from reversing the newest `count` records."""
    total = store.task_count(db)
    index = len(db["history"]) - 1
    steps = 0
    while steps < count and index >= 0:
        kind = db["history"][index]["kind"]
        if kind == "ADD":
            total -= 1
        elif kind == "DEL":
            total += 1
        if total > store.MAX_TASKS:
            return -1
        index -= 1
        steps += 1
    return total


def apply_inverse(db, entry):
    kind = entry["kind"]
    if kind == "ADD":
        store.delete_task(db, entry["id"])
        return
    if kind == "UPDATE":
        task = store.get_task(db, entry["id"])
        if task is None:
            return
        prev = entry["prev"]
        task["priority"] = prev["priority"]
        task["duration"] = prev["duration"]
        task["slot"] = prev["slot"]
        return
    if kind == "DEL":
        store.insert_task(db, dict(entry["prev"]))


def undo(db, count):
    if count < 1 or count > history_size(db):
        return "RANGE", 0
    if projected_count(db, count) < 0:
        return "FULL", 0
    done = 0
    while done < count:
        entry = db["history"].pop()
        apply_inverse(db, entry)
        done += 1
    return None, done
