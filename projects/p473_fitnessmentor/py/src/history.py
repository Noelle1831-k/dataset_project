"""Undo stack: action recording plus exact inverse replay."""

from store import MAX_UNDO, find_exercise, find_member

KIND_LABELS = ("ADD", "DEL", "USER", "AVAIL", "LOG")


def push_undo(store, kind, payload):
    """Record one inverse-capable action, dropping the oldest on overflow."""
    if len(store.undo) >= MAX_UNDO:
        store.undo.pop(0)
    store.undo.append({"kind": kind, "payload": payload})


def has_undo(store):
    """True when at least one action can still be rolled back."""
    return len(store.undo) > 0


def undo_last(store):
    """Pop the newest action and apply its inverse; return the kind label."""
    if len(store.undo) == 0:
        return None
    entry = store.undo.pop()
    kind = entry["kind"]
    payload = entry["payload"]
    if kind == "ADD":
        exercise = payload["exercise"]
        if find_exercise(store, exercise["id"]) is not None:
            del store.exercises[exercise["id"]]
        return "ADD"
    if kind == "DEL":
        exercise = payload["exercise"]
        store.exercises[exercise["id"]] = exercise
        return "DEL"
    if kind == "USER":
        member = payload["member"]
        member_id = member["id"]
        if find_member(store, member_id) is not None:
            del store.members[member_id]
        drop_sessions(store, member_id)
        return "USER"
    if kind == "AVAIL":
        member = payload["member"]
        member["budget"] = payload["old_budget"]
        member["has_budget"] = payload["old_has_budget"]
        return "AVAIL"
    if kind == "LOG":
        session = payload["session"]
        drop_session(store, session["index"], session["member"])
        return "LOG"
    return None


def drop_session(store, index, member_id):
    """Remove a single logged session, preferring the recorded slot."""
    if 0 <= index < len(store.sessions):
        if store.sessions[index]["member"] == member_id:
            del store.sessions[index]
            return True
    for i in range(len(store.sessions) - 1, -1, -1):
        if store.sessions[i]["member"] == member_id:
            del store.sessions[i]
            return True
    return False


def drop_sessions(store, member_id):
    """Remove every session belonging to a rolled back member."""
    kept = []
    removed = 0
    for sess in store.sessions:
        if sess["member"] == member_id:
            removed += 1
        else:
            kept.append(sess)
    store.sessions = kept
    for i in range(len(kept)):
        kept[i]["index"] = i
    return removed
