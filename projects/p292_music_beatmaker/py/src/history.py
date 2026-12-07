from store import MAX_HISTORY, drop_hit, find_hit, put_hit


def push_undo(state, kind, hit_id, old):
    if len(state.history) >= MAX_HISTORY:
        state.history.pop(0)
    state.history.append({"kind": kind, "id": hit_id, "old": old})
    return len(state.history)


def history_depth(state):
    return len(state.history)


def undo_last(state):
    if not state.history:
        return None
    record = state.history.pop()
    kind = record["kind"]
    hit_id = record["id"]
    old = record["old"]
    if kind == "ADD":
        drop_hit(state, hit_id)
    elif kind == "SET":
        if old is not None:
            state.hits[hit_id] = dict(old)
    elif kind == "DEL":
        if old is not None and find_hit(state, hit_id) is None:
            put_hit(state, dict(old))
    return record


def clear_history(state):
    state.history = []
    return 0
