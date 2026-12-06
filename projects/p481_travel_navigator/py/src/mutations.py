"""Create/update/delete state transitions with journal recording."""

import history
from store import Place


def add_place(store, pid, name, category):
    if store.has_place(pid):
        return "ERR DUP_ID"
    if store.extra_place():
        return "ERR CAPACITY"
    place = Place(pid, name, category)
    store.add_place(place)
    history.record(store, ("addplace", pid))
    return "OK ADDPLACE " + str(pid)


def add_route(store, src, dst, minutes, mode):
    if not store.has_place(src) or not store.has_place(dst):
        return "ERR NO_PLACE"
    if store.extra_route():
        return "ERR CAPACITY"
    route = store.add_route(src, dst, minutes, mode)
    history.record(store, ("addroute", route.rid))
    return "OK ADDROUTE " + str(src) + " " + str(dst) + " " + str(minutes)


def del_place(store, pid):
    place = store.get_place(pid)
    if place is None:
        return "ERR NO_PLACE"
    removed = store.incident_routes(pid)
    for route in removed:
        store.routes.pop(route.rid, None)
    store.remove_place(pid)
    history.record(store, ("delplace", place.clone(), [r.clone() for r in removed]))
    return "OK DELPLACE " + str(pid) + " " + str(len(removed))


def mark(store, pid, flag):
    place = store.get_place(pid)
    if place is None:
        return "ERR NO_PLACE"
    old = place.landmark
    place.landmark = flag
    history.record(store, ("mark", pid, old))
    return "OK MARK " + str(pid) + " " + str(flag)


def contact(store, pid, phone):
    place = store.get_place(pid)
    if place is None:
        return "ERR NO_PLACE"
    old = place.contact
    place.contact = phone
    history.record(store, ("contact", pid, old))
    return "OK CONTACT " + str(pid) + " " + str(phone)
