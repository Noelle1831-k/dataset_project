"""Undo stack and inverse state replay."""

import store


def push(state, record):
    state.setdefault("history", []).append(record)


def depth(state):
    return len(state.get("history", []))


def undo(state):
    stack = state.get("history", [])
    if len(stack) == 0:
        return "HISTORY", None
    record = stack.pop()
    kind = record["kind"]
    node_id = record["id"]
    if kind == "ADD":
        state["nodes"].pop(node_id, None)
    elif kind == "UPDATE":
        node = store.find_node(state, node_id)
        if node is None:
            return "HISTORY", None
        node["cost"] = record["cost"]
        node["power"] = record["power"]
    elif kind == "REMOVE":
        state["nodes"][node_id] = record["node"]
    elif kind == "LEARN":
        node = store.find_node(state, node_id)
        if node is None:
            return "HISTORY", None
        node["learned"] = False
    else:
        return "HISTORY", None
    return kind, node_id


def clear(state):
    state["history"] = []
