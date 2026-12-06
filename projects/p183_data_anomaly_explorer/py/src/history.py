"""Undo stack: record mutations and replay their inverse transitions."""

from store import remove_point, overwrite_value, insert_point


def new_history():
    return []


def record(hist, entry):
    """Push one already-applied mutation onto the undo stack."""
    hist.append(entry)


def undo(store, hist):
    """Revert the newest applied mutation; return its id or None."""
    if not hist:
        return None
    entry = hist.pop()
    kind = entry["kind"]
    pid = entry["id"]
    if kind == "ADD":
        removed = remove_point(store, pid)
        if removed is None:
            hist.append(entry)
            return None
        return pid
    if kind == "UPD":
        old_value = entry["old"]
        previous = overwrite_value(store, pid, old_value)
        if previous is None:
            hist.append(entry)
            return None
        return pid
    if kind == "DEL":
        ok = insert_point(store, pid, entry["metric"], entry["value"])
        if not ok:
            hist.append(entry)
            return None
        return pid
    hist.append(entry)
    return None
