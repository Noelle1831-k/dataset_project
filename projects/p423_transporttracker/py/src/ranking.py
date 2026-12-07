"""Deterministic ranking and budgeted trip planning."""

from parser import parse_int, valid_mode
from query import filter_mode, integer_sqrt, squared_distance, manhattan_distance

SPEEDS = {"bus": 20, "train": 50, "taxi": 35}
WAITS = {"bus": 6, "train": 4, "taxi": 1}


def _coordinate(token):
    value = parse_int(token, 10000)
    if value is None:
        return None
    return value


def rank_options(store, xpos, ypos, mode):
    options = []
    for vehicle in filter_mode(store, mode):
        distance = integer_sqrt(squared_distance(vehicle, xpos, ypos))
        entry = dict(vehicle)
        entry["distance"] = distance
        entry["score"] = vehicle["fare"] + 2 * distance
        options.append(entry)
    options.sort(key=lambda item: (item["score"], item["fare"], item["id"]))
    return options


def rank_command(store, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    xpos = _coordinate(args[0])
    ypos = _coordinate(args[1])
    if xpos is None or ypos is None:
        return "ERR ARG"
    mode = args[2]
    if not valid_mode(mode, allow_any=True):
        return "ERR MODE"
    limit = parse_int(args[3], 50)
    if limit is None or limit < 1:
        return "ERR ARG"
    options = rank_options(store, xpos, ypos, mode)
    selected = options[:limit]
    lines = ["RANK " + str(len(selected))]
    for item in selected:
        lines.append("{} {} {} {} {} {} {}".format(
            item["id"], item["mode"], item["line"], item["score"],
            item["fare"], item["distance"], item["capacity"]))
    return "\n".join(lines)


def trip_candidates(store, sx, sy, dx, dy, mode, budget):
    candidates = []
    for vehicle in filter_mode(store, mode):
        walk = manhattan_distance(vehicle["x"], vehicle["y"], sx, sy)
        ride = manhattan_distance(vehicle["x"], vehicle["y"], dx, dy)
        cost = vehicle["fare"] + 3 * walk + 5 * ride
        if cost > budget:
            continue
        eta = 3 * walk + (12 * ride) // SPEEDS[vehicle["mode"]] + WAITS[vehicle["mode"]]
        entry = dict(vehicle)
        entry["cost"] = cost
        entry["eta"] = eta
        entry["walk"] = walk
        entry["ride"] = ride
        candidates.append(entry)
    candidates.sort(key=lambda item: (item["cost"], item["eta"], item["id"]))
    return candidates


def trip_command(store, args):
    if len(args) != 6:
        return "ERR SYNTAX"
    points = []
    for index in range(4):
        points.append(_coordinate(args[index]))
    if any(value is None for value in points):
        return "ERR ARG"
    mode = args[4]
    if not valid_mode(mode, allow_any=True):
        return "ERR MODE"
    budget = parse_int(args[5], 1000000)
    if budget is None:
        return "ERR ARG"
    candidates = trip_candidates(store, points[0], points[1], points[2], points[3], mode, budget)
    selected = candidates[:3]
    if not selected:
        return "NO_ROUTE"
    lines = ["TRIP " + str(len(selected))]
    for item in selected:
        lines.append("{} {} {} {} {} {} {}".format(
            item["id"], item["mode"], item["line"], item["cost"],
            item["eta"], item["walk"], item["ride"]))
    return "\n".join(lines)
