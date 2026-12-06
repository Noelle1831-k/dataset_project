"""Roster queries and event lookups."""
from store import find_event, party_of, find_player


def _ordered(state, eid):
    rows = party_of(state, eid)
    rows.sort(key=lambda row: (-state.players[row["pid"]]["tier"], row["pid"]))
    return rows


def cmd_query(state, tokens):
    if len(tokens) != 2:
        return False, ["ERR BAD_ARGS"]
    eid = tokens[1]
    ev = find_event(state, eid)
    if ev is None:
        return False, ["ERR NO_EVENT"]
    rows = _ordered(state, eid)
    lines = ["ROSTER %s count=%d cap=%d" % (eid, len(rows), ev["capacity"])]
    for row in rows:
        pl = find_player(state, row["pid"])
        lines.append("P %s %s %d %d" % (pl["id"], pl["name"], pl["tier"], row["pref"]))
    return True, lines


def top_event(state):
    """Event with the largest party; ties resolved by ascending id."""
    best_id = None
    best_count = -1
    for ev in state.events.values():
        count = len(party_of(state, ev["id"]))
        if count > best_count or (count == best_count and ev["id"] < best_id):
            best_id = ev["id"]
            best_count = count
    if best_id is None:
        return "-", 0
    return best_id, best_count
