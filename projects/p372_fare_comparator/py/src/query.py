from parser import MODES, normalize_mode


def filter_mode(items, mode):
    if mode is None or mode == "ALL":
        return list(items)
    selected = []
    for item in items:
        if item["mode"] == mode:
            selected.append(item)
    return selected


def visible_plans(store, mode):
    plans = filter_mode(store.all_plans(), mode)
    plans.sort(key=lambda plan: plan["id"])
    return plans


def visible_trips(store):
    trips = store.all_trips()
    trips.sort(key=lambda trip: trip["id"])
    return trips


def find_trip(store, trip_id):
    if trip_id is None:
        return None
    return store.get_trip(trip_id)


def mode_counts(plans):
    counts = {}
    for mode in MODES:
        counts[mode] = 0
    for plan in plans:
        counts[plan["mode"]] += 1
    return counts


def filter_plans_by_ids(plans, ids):
    wanted = set(ids)
    selected = []
    for plan in plans:
        if plan["id"] in wanted:
            selected.append(plan)
    return selected


def parse_stats_mode(tokens):
    if len(tokens) == 1:
        return None, None
    if len(tokens) != 2:
        return None, "ARGS"
    mode = normalize_mode(tokens[1])
    if mode is None:
        return None, "MODE"
    if mode == "ALL":
        return None, None
    return mode, None
