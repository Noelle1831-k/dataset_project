"""Undo stack: record inverses and replay the previous state."""

import store


def record_add(state, body_id):
    entry = {"kind": "add", "id": body_id, "body": None}
    state.history.append(entry)


def record_update(state, body):
    entry = {"kind": "update", "id": body["id"], "body": store.snapshot(body)}
    state.history.append(entry)


def record_delete(state, body):
    entry = {"kind": "delete", "id": body["id"], "body": store.snapshot(body)}
    state.history.append(entry)


def stack_depth(state):
    return len(state.history)


def restore_body(state, entry):
    if entry["kind"] == "add":
        state.remove(entry["id"])
        return "add"
    state.bodies[entry["id"]] = store.snapshot(entry["body"])
    if entry["kind"] == "update":
        return "update"
    return "delete"


def undo(state):
    if stack_depth(state) == 0:
        return None
    entry = state.history.pop()
    if entry["kind"] != "add" and entry["body"] is None:
        return None
    return restore_body(state, entry)
