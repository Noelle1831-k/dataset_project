from parser import AppError
from store import copy_match, make_match


class MutationError(AppError):
    pass


def apply_add(store, history, fields):
    record = make_match(fields)
    store.add(record)
    history.push("ADD", record["id"], None, copy_match(record))
    return "ADD", record["id"]


def apply_update(store, history, fields):
    key = fields["id"]
    old = store.get(key)
    if old is None:
        raise MutationError("NOT_FOUND")
    updated = copy_match(old)
    updated["goals"] = fields["goals"]
    updated["assists"] = fields["assists"]
    updated["minutes"] = fields["minutes"]
    updated["rating"] = fields["rating"]
    store.replace(updated)
    history.push("UPDATE", key, copy_match(old), copy_match(updated))
    return "UPDATE", key


def apply_delete(store, history, key):
    old = store.get(key)
    if old is None:
        raise MutationError("NOT_FOUND")
    store.remove(key)
    history.push("DELETE", key, copy_match(old), None)
    return "DELETE", key


def apply_undo(store, history):
    entry = history.pop()
    if entry is None:
        raise MutationError("NO_HISTORY")
    action = entry["action"]
    key = entry["id"]
    if action == "ADD":
        store.remove(key)
    elif action == "UPDATE":
        store.replace(entry["before"])
    elif action == "DELETE":
        store.add(entry["before"])
    else:
        raise MutationError("NO_HISTORY")
    return action, key
