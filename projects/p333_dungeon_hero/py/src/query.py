"""Room/state formatting and QUERY sub-command routing."""

import analytics
import ranking
import store
from mutations import fail
from parser import in_range, valid_id


def format_room(room):
    """Render one canonical room record line."""
    links = room["links"]
    count = len(links)
    joined = ",".join(links) if count > 0 else "-"
    line = "ROOM " + room["id"] + " depth=" + str(room["depth"])
    line += " ehp=" + str(room["ehp"]) + "/" + str(room["emax"])
    line += " eatk=" + str(room["eatk"])
    line += " gold=" + str(room["gold"])
    line += " key=" + str(room["key"])
    line += " hidden=" + str(room["hidden"])
    line += " cleared=" + str(room["cleared"])
    line += " links=" + str(count) + ":" + joined
    return line


def state_line(state):
    hero = state["hero"]
    line = "STATE hp=" + str(hero["hp"]) + "/" + str(hero["maxhp"])
    line += " atk=" + str(hero["atk"])
    line += " def=" + str(hero["def"])
    line += " gold=" + str(hero["gold"])
    line += " keys=" + str(hero["keys"])
    line += " potions=" + str(hero["potions"])
    line += " room=" + hero["room"]
    line += " alive=" + str(hero["alive"])
    line += " undoable=" + str(len(state["history"]))
    return line


def all_lines(state):
    ids = store.all_ids(state)
    lines = ["OK QUERY ALL n=" + str(len(ids))]
    for rid in ids:
        lines.append(format_room(store.lookup(state, rid)))
    return "\n".join(lines)


def run_query(state, args):
    if state["hero"] is None:
        return fail("NO_INIT")
    if len(args) == 0:
        return state_line(state)
    head = args[0].upper()
    if head == "STATE" and len(args) == 1:
        return state_line(state)
    if head == "ALL" and len(args) == 1:
        return all_lines(state)
    if head == "STATS" and len(args) == 1:
        return analytics.stats_line(state)
    if head == "TOP":
        if len(args) != 2:
            return fail("BAD_CMD")
        limit = in_range(args[1], 1, 1000)
        if limit is None:
            return fail("BAD_ARG")
        return ranking.top_line(state, limit)
    if len(args) != 1:
        return fail("BAD_CMD")
    rid = args[0]
    if not valid_id(rid):
        return fail("BAD_ARG")
    room = store.lookup(state, rid)
    if room is None:
        return fail("ROOM_NOT_FOUND")
    return format_room(room)
