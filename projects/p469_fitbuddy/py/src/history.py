"""Undo/rollback stack: records inverse operations and replays them."""

from store import Exercise, Store


def push(store, record):
    """Append one inverse-action descriptor onto the bounded undo stack."""
    store.history.append(record)
    if len(store.history) > 5000:
        del store.history[0]
    return len(store.history)


def record_add(ex):
    """Undoing an insert means removing the freshly created row."""
    return {"kind": "add", "exid": ex.exid}


def record_update(old_snap):
    """Undoing an update means writing the previous field vector back."""
    return {"kind": "update", "snap": dict(old_snap)}


def record_delete(ex):
    """Undoing a delete re-inserts the captured snapshot."""
    return {"kind": "delete", "snap": ex.snapshot()}


def record_goal(goal, level, equip):
    """Goal changes are global, so the whole profile triple is captured."""
    return {"kind": "goal", "goal": goal, "level": level, "equip": equip}


def record_log(log):
    """Undoing a session log removes the appended row by identity."""
    return {"kind": "log", "log": log}


def apply_inverse(store, record):
    """Replay exactly one inverse action; unknown kinds are ignored."""
    kind = record.get("kind")
    if kind == "add":
        store.remove(record["exid"])
        return True
    if kind == "update":
        snap = record["snap"]
        ex = store.get(snap["exid"])
        if ex is None:
            return False
        ex.name = snap["name"]
        ex.muscle = snap["muscle"]
        ex.equip = snap["equip"]
        ex.intensity = snap["intensity"]
        ex.minutes = snap["minutes"]
        ex.sets = snap["sets"]
        ex.cal = snap["cal"]
        return True
    if kind == "delete":
        snap = record["snap"]
        if store.get(snap["exid"]) is not None:
            return False
        store.add(Exercise(snap["exid"], snap["name"], snap["muscle"], snap["equip"],
                           snap["intensity"], snap["minutes"], snap["sets"], snap["cal"]))
        return True
    if kind == "goal":
        store.goal = record["goal"]
        store.level = record["level"]
        store.equip = record["equip"]
        return True
    if kind == "log":
        log = record["log"]
        for i in range(len(store.logs) - 1, -1, -1):
            cur = store.logs[i]
            if cur is log:
                del store.logs[i]
                return True
        return False
    return False


def undo(store, count):
    """Roll back up to count recorded mutations, newest first."""
    done = 0
    remaining = count
    while remaining > 0 and store.history:
        record = store.history.pop()
        apply_inverse(store, record)
        done += 1
        remaining -= 1
    return done
