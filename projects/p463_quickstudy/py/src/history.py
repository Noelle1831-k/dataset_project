"""Undo stack holding complete store snapshots before successful mutations."""

import store

stack = []


def clear():
    stack.clear()


def record(operation, item_id):
    entry = {
        "op": operation,
        "id": item_id,
        "items": store.clone_items(),
    }
    stack.append(entry)
    return len(stack)


def depth():
    return len(stack)


def undo():
    if len(stack) == 0:
        return ["ERR NOTHING"]
    entry = stack.pop()
    store.replace_all(entry["items"])
    return ["OK UNDO " + entry["op"] + "|" + entry["id"]]


def last_entry():
    if len(stack) == 0:
        return None
    return stack[-1]
