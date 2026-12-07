"""Undo stack replay: pops the newest snapshot and restores session fields."""

import store


def record_count(session):
    return len(session["history"])


def undo(session):
    stack = session["history"]
    if not stack:
        return None
    record = stack.pop()
    session["score"] = record["score"]
    session["combo"] = record["combo"]
    session["max_combo"] = record["max_combo"]
    session["fuel"] = record["fuel"]
    session["drifts"] = record["drifts"]
    session["corner_index"] = record["corner_index"]
    session["grip_bp"] = record["grip_bp"]
    session["power_bp"] = record["power_bp"]
    session["weight_bp"] = record["weight_bp"]
    return record


def replay(session, records):
    restored = 0
    while records:
        store.push_history(session, records.pop(0))
        restored += 1
    return restored
