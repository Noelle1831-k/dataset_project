def apply_set(store, hist, r, c, value):
    if not store.initialized:
        return "ERR NO_INIT"
    if not store.in_bounds(r, c):
        return "ERR RANGE"
    if store.path_contains(r, c):
        return "ERR IN_PATH"
    if value < 0 or value > store.target:
        return "ERR RANGE"
    old_value = store.get(r, c)
    if value == 0 and old_value == 0:
        return "ERR NOT_FOUND"
    if not hist.can_push():
        return "ERR HISTORY_FULL"
    store.put(r, c, value)
    hist.record_set(r, c, old_value)
    return None


def apply_step(store, hist, r, c):
    if not store.initialized:
        return "ERR NO_INIT"
    if not store.in_bounds(r, c):
        return "ERR RANGE"
    if len(store.path) >= store.target:
        return "ERR COMPLETE"
    value = store.get(r, c)
    if value == 0:
        return "ERR NOT_FOUND"
    if len(store.path) == 0:
        if value != 1:
            return "ERR INVALID_MOVE"
    else:
        last = store.path[-1]
        distance = abs(last[0] - r) + abs(last[1] - c)
        expected = store.get(last[0], last[1]) + 1
        if distance != 1 or value != expected:
            return "ERR INVALID_MOVE"
    if not hist.can_push():
        return "ERR HISTORY_FULL"
    if not store.push_path(r, c):
        return "ERR PATH_FULL"
    hist.record_step(r, c, value)
    return None
