from parser import MODES
from store import effective_time


def stats(store, scope):
    routes = []
    for route in store.ordered():
        if scope == "ALL" or route["mode"] == scope:
            routes.append(route)
    count = len(routes)
    total_distance = 0
    total_duration = 0
    total_cost = 0
    min_duration = 0
    max_duration = 0
    fastest_id = "-"
    fastest_eff = 0
    cheapest_id = "-"
    cheapest_cost = 0
    for route in routes:
        total_distance += route["distance"]
        total_duration += route["duration"]
        total_cost += route["cost"]
        effective = effective_time(route)
        if min_duration == 0 or route["duration"] < min_duration:
            min_duration = route["duration"]
        if route["duration"] > max_duration:
            max_duration = route["duration"]
        if fastest_id == "-" or effective < fastest_eff:
            fastest_id = route["id"]
            fastest_eff = effective
        elif effective == fastest_eff and route["id"] < fastest_id:
            fastest_id = route["id"]
            fastest_eff = effective
        if cheapest_id == "-" or route["cost"] < cheapest_cost:
            cheapest_id = route["id"]
            cheapest_cost = route["cost"]
        elif route["cost"] == cheapest_cost and route["id"] < cheapest_id:
            cheapest_id = route["id"]
            cheapest_cost = route["cost"]
    mean_duration = total_duration // count if count > 0 else 0
    mean_cost = total_cost // count if count > 0 else 0
    lines = ["STATS " + scope + " " + str(count)]
    lines.append("TOTAL_DISTANCE " + str(total_distance))
    lines.append("TOTAL_DURATION " + str(total_duration))
    lines.append("TOTAL_COST " + str(total_cost))
    lines.append("MEAN_DURATION " + str(mean_duration))
    lines.append("MEAN_COST " + str(mean_cost))
    lines.append("MIN_DURATION " + str(min_duration))
    lines.append("MAX_DURATION " + str(max_duration))
    lines.append("FASTEST " + fastest_id + " " + str(fastest_eff))
    lines.append("CHEAPEST " + cheapest_id + " " + str(cheapest_cost))
    return lines
