"""Deterministic multi-key ranking of confirmed attendees."""

from parser import exact_arity, parse_int
from store import find_event, guest_list


def rank_key(guest):
    return (-guest["party"], guest["tier"], guest["id"])


def rank_score(guest):
    return guest["party"] * 100 + (4 - guest["tier"]) * 20


def select_confirmed(event):
    chosen = []
    for guest in guest_list(event):
        if guest["status"] == "YES":
            chosen.append(guest)
    chosen.sort(key=rank_key)
    return chosen


def handle_rank(state, parts):
    if not exact_arity(parts, 3):
        return ["ERR ARITY"]
    eid = parts[1]
    limit = parse_int(parts[2], 1, 50)
    if limit is None:
        return ["ERR BAD_COUNT"]
    event = find_event(state, eid)
    if event is None:
        return ["ERR NO_EVENT"]
    chosen = select_confirmed(event)
    taken = len(chosen)
    if limit < taken:
        taken = limit
    lines = ["RANK %s %d %d" % (eid, len(chosen), taken)]
    position = 0
    while position < taken:
        guest = chosen[position]
        position += 1
        lines.append(
            "%d %s %d %d %d"
            % (position, guest["id"], guest["party"], guest["tier"], rank_score(guest))
        )
    return lines
