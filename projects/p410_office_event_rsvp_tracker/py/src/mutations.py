"""Create and update state transitions with invariant checks."""

from parser import exact_arity, is_name_token, parse_int, parse_status
from store import (
    MAX_EVENTS,
    MAX_GUESTS,
    add_event,
    add_guest,
    find_event,
    find_guest,
    new_event,
    new_guest,
)
import history as hist


def validate_event_args(parts):
    eid = parts[1]
    if not is_name_token(eid, 16):
        return "ERR BAD_ID", None, None, None, None
    name = parts[2]
    if not is_name_token(name, 24):
        return "ERR BAD_NAME", None, None, None, None
    capacity = parse_int(parts[3], 1, 500)
    if capacity is None:
        return "ERR BAD_CAPACITY", None, None, None, None
    start = parse_int(parts[4], 0, 1000000)
    if start is None:
        return "ERR BAD_TIME", None, None, None, None
    return None, eid, name, capacity, start


def handle_event(state, parts):
    if not exact_arity(parts, 5):
        return "ERR ARITY"
    code, eid, name, capacity, start = validate_event_args(parts)
    if code is not None:
        return code
    if find_event(state, eid) is not None:
        return "ERR DUP_EVENT"
    if len(state["events"]) >= MAX_EVENTS:
        return "ERR FULL"
    event = new_event(eid, name, capacity, start)
    add_event(state, event)
    hist.push(state, {"kind": "EVENT", "eid": eid})
    return "OK EVENT %s %d %d" % (eid, capacity, start)


def handle_invite(state, parts):
    if not exact_arity(parts, 4):
        return "ERR ARITY"
    eid = parts[1]
    gid = parts[2]
    if not is_name_token(gid, 12):
        return "ERR BAD_ID"
    tier = parse_int(parts[3], 1, 3)
    if tier is None:
        return "ERR BAD_TIER"
    event = find_event(state, eid)
    if event is None:
        return "ERR NO_EVENT"
    if find_guest(event, gid) is not None:
        return "ERR DUP_GUEST"
    if len(event["guests"]) >= MAX_GUESTS:
        return "ERR FULL"
    guest = new_guest(gid, tier)
    add_guest(event, guest)
    hist.push(state, {"kind": "INVITE", "eid": eid, "guest": gid})
    return "OK INVITE %s %s %d" % (eid, gid, tier)


def check_rsvp(parts):
    status = parse_status(parts[3], False)
    if status is None:
        return "ERR BAD_STATUS", None, None, None
    party = parse_int(parts[4], 1, 20)
    if party is None:
        return "ERR BAD_PARTY", None, None, None
    ts = parse_int(parts[5], 0, 1000000)
    if ts is None:
        return "ERR BAD_TIME", None, None, None
    return None, status, party, ts


def handle_rsvp(state, parts):
    if not exact_arity(parts, 6):
        return "ERR ARITY"
    code, status, party, ts = check_rsvp(parts)
    if code is not None:
        return code
    eid = parts[1]
    gid = parts[2]
    event = find_event(state, eid)
    if event is None:
        return "ERR NO_EVENT"
    guest = find_guest(event, gid)
    if guest is None:
        return "ERR NO_GUEST"
    action = {
        "kind": "RSVP",
        "eid": eid,
        "guest": gid,
        "prev_status": guest["status"],
        "prev_party": guest["party"],
        "prev_ts": guest["ts"],
    }
    hist.push(state, action)
    stored = 0
    if status != "NO":
        stored = party
    guest["status"] = status
    guest["party"] = stored
    guest["ts"] = ts
    return "OK RSVP %s %s %s %d" % (eid, gid, status, stored)
