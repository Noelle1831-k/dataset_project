from store import copy_route, MAX_HISTORY


def add_route(store, history, route):
    if len(history.ops) >= MAX_HISTORY:
        return "ERR FULL_HISTORY"
    status = store.add(route)
    if status != "OK":
        return status
    history.push("ADD", copy_route(route))
    return "OK"


def update_route(store, history, route_id, duration, cost, traffic):
    current = store.find(route_id)
    if current is None:
        return "ERR NOT_FOUND"
    if len(history.ops) >= MAX_HISTORY:
        return "ERR FULL_HISTORY"
    history.push("UPDATE", copy_route(current))
    current["duration"] = duration
    current["cost"] = cost
    current["traffic"] = traffic
    return "OK"


def delete_route(store, history, route_id):
    current = store.find(route_id)
    if current is None:
        return "ERR NOT_FOUND"
    if len(history.ops) >= MAX_HISTORY:
        return "ERR FULL_HISTORY"
    history.push("DEL", copy_route(current))
    store.remove(route_id)
    return "OK"
