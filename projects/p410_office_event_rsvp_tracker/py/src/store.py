"""Entity containers and lookup helpers for events and guests."""

MAX_EVENTS = 100
MAX_GUESTS = 300
MAX_ACTIONS = 1600


def new_state():
    state = {"events": {}, "actions": []}
    return state


def new_event(eid, name, capacity, start):
    event = {"id": eid, "name": name, "capacity": capacity, "start": start, "guests": {}}
    return event


def new_guest(gid, tier):
    guest = {"id": gid, "tier": tier, "status": "PENDING", "party": 0, "ts": -1}
    return guest


def event_count(state):
    return len(state["events"])


def find_event(state, eid):
    return state["events"].get(eid)


def find_guest(event, gid):
    if event is None:
        return None
    return event["guests"].get(gid)


def add_event(state, event):
    if len(state["events"]) >= MAX_EVENTS:
        return False
    state["events"][event["id"]] = event
    return True


def remove_event(state, eid):
    if eid in state["events"]:
        del state["events"][eid]
        return True
    return False


def add_guest(event, guest):
    if len(event["guests"]) >= MAX_GUESTS:
        return False
    event["guests"][guest["id"]] = guest
    return True


def remove_guest(event, gid):
    if gid in event["guests"]:
        del event["guests"][gid]
        return True
    return False


def guest_list(event):
    items = []
    for gid in event["guests"]:
        items.append(event["guests"][gid])
    return items
