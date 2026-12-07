"""Bounded undo stack storing inverse operations for each mutation."""
from store import MAX_HISTORY, add_track, clone_track, drop_track, get_track


def init_history():
    return []


def record(hist, entry):
    if len(hist) >= MAX_HISTORY:
        hist.pop(0)
    hist.append(entry)


def record_def(hist, tid):
    record(hist, {"kind": "DEF", "id": tid})


def record_push(hist, tid, prev_count):
    record(hist, {"kind": "PUSH", "id": tid, "prev": prev_count})


def record_view(hist, tid, zoom, pan, rot):
    record(hist, {"kind": "VIEW", "id": tid, "zoom": zoom, "pan": pan, "rot": rot})


def record_drop(hist, track):
    record(hist, {"kind": "DROP", "id": track["id"], "snapshot": clone_track(track)})


def undo(store, hist):
    """Replay the newest inverse operation; report an empty stack."""
    if not hist:
        return "ERR HISTORY_EMPTY"
    entry = hist.pop()
    kind = entry["kind"]
    tid = entry["id"]
    if kind == "DEF":
        drop_track(store, tid)
    elif kind == "PUSH":
        track = get_track(store, tid)
        if track is not None:
            del track["samples"][entry["prev"]:]
    elif kind == "VIEW":
        track = get_track(store, tid)
        if track is not None:
            track["zoom"] = entry["zoom"]
            track["pan"] = entry["pan"]
            track["rot"] = entry["rot"]
    else:
        add_track(store, clone_track(entry["snapshot"]))
    return "OK UNDO " + kind + " " + tid
