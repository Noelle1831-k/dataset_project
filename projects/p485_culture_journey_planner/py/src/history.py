"""Undo stack: inverse replay of the most recent successful mutation."""


def history_size(state):
    return len(state.history)


def undo(state):
    entry = state.pop_record()
    if entry is None:
        return "ERR NO_UNDO"
    action = entry["action"]
    if action == "ADD_SITE":
        state.drop_site(entry["site"])
    elif action == "ADD_TRIP":
        state.drop_trip(entry["trip"])
    elif action == "PLAN":
        trip = state.trip(entry["trip"])
        if trip is None:
            return "ERR NO_UNDO"
        visit = state.find_visit(trip, entry["site"])
        if visit is not None:
            trip["visits"].remove(visit)
    elif action == "UNPLAN":
        trip = state.trip(entry["trip"])
        if trip is None:
            return "ERR NO_UNDO"
        trip["visits"].append({"site": entry["site"], "day": entry["day"]})
    elif action == "RATE":
        site = state.site(entry["site"])
        if site is None:
            return "ERR NO_UNDO"
        site["rating"] = entry["old"]
    else:
        return "ERR NO_UNDO"
    return "OK " + action
