"""State container and exercise record helpers."""

MAX_EXERCISES = 500


def blank_state():
    return {
        "ready": False,
        "sport": "",
        "goal": "",
        "target": 0,
        "exercises": [],
    }


def create_record(ex_id, kind, sets_count, reps, load, duration):
    return {
        "id": ex_id,
        "type": kind,
        "sets": sets_count,
        "reps": reps,
        "load": load,
        "duration": duration,
        "sessions": 0,
        "total_reps": 0,
        "rpe_max": 0,
    }


def lookup(state, ex_id):
    for ex in state["exercises"]:
        if ex["id"] == ex_id:
            return ex
    return None


def insert(state, record):
    if len(state["exercises"]) >= MAX_EXERCISES:
        return False
    state["exercises"].append(record)
    return True


def delete(state, ex_id):
    items = state["exercises"]
    for index in range(len(items)):
        if items[index]["id"] == ex_id:
            removed = items.pop(index)
            return removed
    return None


def clone(record):
    if record is None:
        return None
    return dict(record)


def restore(target, snapshot):
    for key in ("type", "sets", "reps", "load", "duration",
                "sessions", "total_reps", "rpe_max"):
        target[key] = snapshot[key]


def sorted_records(state):
    return sorted(state["exercises"], key=lambda ex: ex["id"])


def as_snapshot_list(state):
    return [clone(ex) for ex in sorted_records(state)]
