"""Integer aggregate statistics and deterministic best-item selection."""

import store


def median_value(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def best_collected(state):
    best = None
    for index in range(len(store.TREASURES)):
        if not state["collected"][index]:
            continue
        if best is None:
            best = index
            continue
        item = store.TREASURES[index]
        leader = store.TREASURES[best]
        if item["value"] > leader["value"]:
            best = index
        elif item["value"] == leader["value"]:
            if item["weight"] < leader["weight"] or item["id"] < leader["id"]:
                best = index
    return best


def stats_command(state):
    values = []
    weight_sum = 0
    value_sum = 0
    for index in range(len(store.TREASURES)):
        if state["collected"][index]:
            item = store.TREASURES[index]
            values.append(item["value"])
            value_sum += item["value"]
            weight_sum += item["weight"]
    count = len(values)
    mean_value = 0 if count == 0 else value_sum // count
    middle_value = median_value(values)
    best = best_collected(state)
    best_id = "NONE" if best is None else store.TREASURES[best]["id"]
    print("STATS actions=%d undos=%d dives=%d scans=%d collected=%d value=%d weight=%d mean=%d median=%d top=%s sites=%d oxygen=%d" % (
        state["ops"], state["undos"], state["dives"], state["scans"], count,
        value_sum, weight_sum, mean_value, middle_value, best_id,
        store.visited_count(state), state["oxygen"]))
