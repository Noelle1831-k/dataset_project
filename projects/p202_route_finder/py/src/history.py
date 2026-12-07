VALID_ACTIONS = ("ADD", "UPDATE", "DELETE")

def record_action(history, action, road):
    if action not in VALID_ACTIONS:
        return False
    history.append((action, dict(road)))
    return True

def record_add(history, road):
    return record_action(history, "ADD", road)

def record_update(history, old):
    return record_action(history, "UPDATE", old)

def record_delete(history, road):
    return record_action(history, "DELETE", road)

def apply_inverse(store, action, road):
    if action == "ADD":
        store.remove(road["id"])
        return True
    if action in ("UPDATE", "DELETE"):
        store.put(dict(road))
        return True
    return False

def undo(store, history):
    if not history:
        return None
    action, road = history.pop()
    if not apply_inverse(store, action, road):
        return None
    return action, road["id"]
