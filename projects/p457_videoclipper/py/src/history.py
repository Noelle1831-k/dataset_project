ACT_ADD = "add"
ACT_TRIM = "trim"
ACT_DELETE = "delete"


def record_add(store, clip_id):
    store.history.append({"action": ACT_ADD, "id": clip_id, "item": None})


def record_change(store, action, clip):
    store.history.append({
        "action": action,
        "id": clip["id"],
        "item": dict(clip),
    })


def can_undo(store, steps):
    return steps > 0 and steps <= len(store.history)


def undo(store, steps):
    if not can_undo(store, steps):
        return False
    for _ in range(steps):
        entry = store.history.pop()
        action = entry["action"]
        if action == ACT_ADD:
            store.remove(entry["id"])
        elif action == ACT_TRIM or action == ACT_DELETE:
            if entry["item"] is not None:
                store.put(dict(entry["item"]))
    return True
