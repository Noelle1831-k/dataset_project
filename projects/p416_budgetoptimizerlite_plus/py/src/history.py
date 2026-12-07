"""Bounded action log and the inverse replay used by UNDO."""

MAX_HISTORY = 4096


def push_add(store, ent):
    if len(store.history) >= MAX_HISTORY:
        return False
    store.history.append({"op": "ADD", "ent": ent.clone(), "cat": "", "old": 0, "had": 0})
    return True


def push_update(store, before):
    if len(store.history) >= MAX_HISTORY:
        return False
    store.history.append({"op": "UPDATE", "ent": before.clone(), "cat": "", "old": 0, "had": 0})
    return True


def push_del(store, before):
    if len(store.history) >= MAX_HISTORY:
        return False
    store.history.append({"op": "DEL", "ent": before.clone(), "cat": "", "old": 0, "had": 0})
    return True


def push_limit(store, cat, old, had):
    if len(store.history) >= MAX_HISTORY:
        return False
    store.history.append({"op": "LIMIT", "ent": None, "cat": cat, "old": old, "had": 1 if had else 0})
    return True


def depth(store):
    return len(store.history)


def undo(store, n):
    """Replay up to n inverse actions; returns how many were applied."""
    applied = 0
    while applied < n and store.history:
        rec = store.history.pop()
        op = rec["op"]
        if op == "ADD":
            store.items.pop(rec["ent"].eid, None)
        elif op == "UPDATE":
            ent = rec["ent"]
            store.items[ent.eid] = ent
        elif op == "DEL":
            ent = rec["ent"]
            store.items[ent.eid] = ent
        elif op == "LIMIT":
            cat = rec["cat"]
            if rec["had"]:
                store.limits[cat] = rec["old"]
            else:
                store.limits.pop(cat, None)
        applied += 1
    return applied
