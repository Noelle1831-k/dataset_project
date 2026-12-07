"""Filtering and sorted listing over the guest roster."""

from parser import parse_status
from store import find_event, guest_list


def sorted_guests(event):
    items = guest_list(event)
    items.sort(key=lambda g: g["id"])
    return items


def guest_row(guest):
    return "%s %d %s %d %d" % (
        guest["id"],
        guest["tier"],
        guest["status"],
        guest["party"],
        guest["ts"],
    )


def collect_rows(event, wanted):
    rows = []
    for guest in sorted_guests(event):
        if wanted is not None and guest["status"] != wanted:
            continue
        rows.append(guest_row(guest))
    return rows


def handle_list(state, parts):
    if len(parts) != 2 and len(parts) != 3:
        return ["ERR ARITY"]
    eid = parts[1]
    event = find_event(state, eid)
    if event is None:
        return ["ERR NO_EVENT"]
    wanted = None
    if len(parts) == 3:
        wanted = parse_status(parts[2], True)
        if wanted is None:
            return ["ERR BAD_STATUS"]
    rows = collect_rows(event, wanted)
    lines = ["LIST %s %d" % (eid, len(rows))]
    for row in rows:
        lines.append(row)
    return lines
