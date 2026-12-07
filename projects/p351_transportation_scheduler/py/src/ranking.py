from parser import mode_rank
from query import select
from store import effective_time


def score(route, effective):
    return effective * 1000 + route["cost"]


def order_key(route):
    effective = effective_time(route)
    return (score(route, effective), mode_rank(route["mode"]), route["id"])


def option_line(position, route):
    effective = effective_time(route)
    value = score(route, effective)
    text = "OPTION " + str(position) + " " + route["id"]
    text += " " + route["mode"] + " " + str(effective)
    text += " " + str(route["cost"]) + " " + str(value)
    return text


def top(store, origin, destination, max_cost, limit):
    candidates = select(store, origin, destination, max_cost)
    ordered = sorted(candidates, key=order_key)
    result = []
    index = 0
    while index < len(ordered) and index < limit:
        result.append(ordered[index])
        index += 1
    return result
