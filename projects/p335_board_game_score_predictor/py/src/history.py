"""Undo stack that replays the inverse of the last mutating command."""

from store import find_index, find_player, player_snapshot, remove_player, restore_player


def new_history():
    return {"entries": []}


def clear_history(history):
    history["entries"] = []
    return history


def push_add(history, pid):
    history["entries"].append({"kind": "ADD", "pid": pid, "snap": None})


def push_record(history, pid, snapshot):
    history["entries"].append({"kind": "RECORD", "pid": pid, "snap": dict(snapshot)})


def history_depth(history):
    return len(history["entries"])


def peek_entry(history):
    entries = history["entries"]
    if not entries:
        return None
    return entries[len(entries) - 1]


def drop_entry(history):
    entries = history["entries"]
    if not entries:
        return None
    return entries.pop()


def undo_add(store, pid):
    return remove_player(store, pid)


def undo_record(store, pid, snapshot):
    index = find_index(store, pid)
    if index < 0:
        return False
    restore_player(store, index, snapshot)
    return True


def perform_undo(store, history):
    entry = peek_entry(history)
    if entry is None:
        return ("ERR", "EMPTY_HISTORY", 0)
    if not store["initialized"]:
        return ("ERR", "NO_INIT", 0)
    drop_entry(history)
    pid = entry["pid"]
    if entry["kind"] == "ADD":
        removed = undo_add(store, pid)
        if not removed:
            return ("ERR", "NO_PLAYER", pid)
        return ("OK", "ADD", pid)
    current = find_player(store, pid)
    if current is None:
        return ("ERR", "NO_PLAYER", pid)
    restored = undo_record(store, pid, entry["snap"])
    if not restored:
        return ("ERR", "NO_PLAYER", pid)
    return ("OK", "RECORD", pid)
