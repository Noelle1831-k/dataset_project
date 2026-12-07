from parser import mode_rank
from store import effective_time


def matches(route, origin, destination, max_cost):
    if route["origin"] != origin:
        return False
    if route["destination"] != destination:
        return False
    if route["cost"] > max_cost:
        return False
    return True


def select(store, origin, destination, max_cost):
    found = []
    for route in store.ordered():
        if matches(route, origin, destination, max_cost):
            found.append(route)
    return found


def render(route):
    text = "ROUTE " + route["id"] + " " + route["origin"]
    text += " " + route["destination"] + " " + route["mode"]
    text += " " + str(route["distance"]) + " " + str(route["duration"])
    text += " " + str(route["cost"]) + " " + str(route["traffic"])
    text += " " + str(effective_time(route))
    return text
