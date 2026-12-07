"""Route filtering and id-ordered selection for LIST."""

from ranking import compute_score


def route_matches(route, mode, max_score):
    if mode != "*" and route["mode"] != mode:
        return False
    return compute_score(route) <= max_score


def select_routes(store, mode, max_score):
    chosen = []
    for rid in store.ids():
        route = store.get(rid)
        if route_matches(route, mode, max_score):
            chosen.append(route)
    return chosen


def count_selected(store, mode, max_score):
    selected = select_routes(store, mode, max_score)
    return len(selected)


def format_route(route):
    parts = ["ROUTE", route["id"], route["mode"], route["origin"],
             route["dest"], str(route["dist"]), str(route["minutes"]),
             str(route["cost"]), str(route["traffic"]),
             str(compute_score(route))]
    return " ".join(parts)
