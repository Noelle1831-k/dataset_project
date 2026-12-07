"""Integer scoring and deterministic multi-key ranking."""


def base_score(rec):
    kind = rec["type"]
    sets_count = rec["sets"]
    reps = rec["reps"]
    load = rec["load"]
    duration = rec["duration"]
    if kind == "STRENGTH":
        value = sets_count * reps * (load + 10) + duration * 15
    elif kind == "CARDIO":
        value = reps * (duration + load + 5) + sets_count * 20
    else:
        value = sets_count * (duration + reps + 20) + load * 2
    return value


def record_score(rec):
    return base_score(rec) + rec["sessions"] * 100


def rank_key(rec):
    return (-record_score(rec), -rec["duration"], rec["id"])


def ordered_records(records):
    return sorted(records, key=rank_key)


def top_records(state, limit):
    ordered = ordered_records(state["exercises"])
    count = min(limit, len(ordered))
    return ordered[:count]


def best_record(state):
    ordered = ordered_records(state["exercises"])
    if not ordered:
        return None
    return ordered[0]
