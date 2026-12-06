"""In-memory containers, limits, and lookup helpers."""

MEMBER_LIMIT = 100
VITAL_LIMIT = 5000
GOAL_LIMIT = 500
EVENT_LIMIT = 2000
HISTORY_LIMIT = 1000


def new_store():
    return {
        "members": {},
        "vitals": [],
        "goals": {},
        "events": {},
        "history": [],
        "seq": 0,
    }


def member_count(store):
    return len(store["members"])


def find_member(store, mid):
    return store["members"].get(mid)


def find_event(store, eid):
    return store["events"].get(eid)


def goal_key(mid, kind):
    return mid + "|" + kind


def find_goal(store, mid, kind):
    return store["goals"].get(goal_key(mid, kind))


def latest_vital(store, mid, kind):
    value = None
    for rec in store["vitals"]:
        if rec["mid"] == mid and rec["kind"] == kind:
            value = rec["value"]
    return value


def vital_count(store):
    return len(store["vitals"])


def goal_count(store):
    return len(store["goals"])


def event_count(store):
    return len(store["events"])


def member_has_data(store, mid):
    if any(rec["mid"] == mid for rec in store["vitals"]):
        return True
    if any(mid == key.split("|", 1)[0] for key in store["goals"]):
        return True
    if any(ev["mid"] == mid for ev in store["events"].values()):
        return True
    return False


def next_sequence(store):
    store["seq"] += 1
    return store["seq"]


def members_sorted(store):
    return sorted(store["members"].values(), key=lambda item: item["id"])


def all_events_sorted(store):
    return sorted(store["events"].values(), key=lambda ev: (ev["day"], ev["eid"]))


def events_for_member(store, mid):
    result = []
    for ev in store["events"].values():
        if ev["mid"] == mid:
            result.append(ev)
    result.sort(key=lambda ev: (ev["day"], ev["eid"]))
    return result
