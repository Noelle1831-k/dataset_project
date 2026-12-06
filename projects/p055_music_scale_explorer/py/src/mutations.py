"""State transitions: create, delete, transpose and playback mutations."""

from store import Scale


def add_scale(store, sid, name, root, degrees):
    """Register a brand new scale inside the bounded registry."""
    if store.get(sid) is not None:
        return False, "ERR DUP", None
    if store.is_full():
        return False, "ERR LIMIT", None
    scale = Scale(sid, name, root, degrees)
    store.insert(scale)
    record = {"kind": "add", "id": sid}
    return True, "OK ADD " + sid, record


def del_scale(store, sid):
    """Remove a scale, keeping a snapshot so undo can restore it."""
    gone = store.remove(sid)
    if gone is None:
        return False, "ERR NOTFOUND", None
    record = {"kind": "del", "id": sid, "snapshot": gone.copy()}
    return True, "OK DEL " + sid, record


def transpose_scale(store, sid, delta):
    """Shift the root pitch class by delta semitones, modulo twelve."""
    scale = store.get(sid)
    if scale is None:
        return False, "ERR NOTFOUND", None
    raw = scale.root + delta
    scale.root = ((raw % 12) + 12) % 12
    scale.rev += 1
    text = "OK TRANSPOSE " + sid + " " + str(scale.root)
    record = {"kind": "transpose", "id": sid, "delta": delta}
    return True, text, record


def play_scale(store, sid, n):
    """Render n ascending notes of a scale and count one performance."""
    scale = store.get(sid)
    if scale is None:
        return False, "ERR NOTFOUND", None
    parts = ["PLAY", sid]
    idx = 0
    while idx < n:
        parts.append(str(scale.note_at(idx)))
        idx += 1
    scale.plays += 1
    scale.rev += 1
    record = {"kind": "play", "id": sid}
    return True, " ".join(parts), record
