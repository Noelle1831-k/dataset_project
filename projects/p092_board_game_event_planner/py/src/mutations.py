"""State transitions for creating events, players, games and sessions."""
from parser import parse_int, is_name, date_parts_ok, arity
from store import (
    MAX_EVENTS, MAX_PLAYERS, MAX_GAMES, MAX_SESSIONS, MAX_ATTENDEES,
    find_event, find_player, find_game, find_session, find_attendee,
    add_attendee, remove_attendee, party_of,
)


def _err(code):
    return False, ["ERR " + code]


def cmd_event(state, tokens):
    if not arity(tokens, 6):
        return _err("BAD_ARGS")
    eid, title = tokens[1], tokens[2]
    date = parse_int(tokens[3], 20000101, 21001231)
    cap = parse_int(tokens[4], 1, 500)
    minutes = parse_int(tokens[5], 30, 1440)
    if not is_name(eid) or not is_name(title) or date is None or not date_parts_ok(date):
        return _err("BAD_ARGS")
    if cap is None or minutes is None:
        return _err("BAD_ARGS")
    if find_event(state, eid) is not None:
        return _err("DUP_ID")
    if len(state.events) >= MAX_EVENTS:
        return _err("BAD_ARGS")
    state.events[eid] = {
        "id": eid, "title": title, "date": date,
        "capacity": cap, "minutes": minutes,
    }
    return True, ["OK EVENT " + eid]


def cmd_player(state, tokens):
    if not arity(tokens, 4):
        return _err("BAD_ARGS")
    pid, name = tokens[1], tokens[2]
    tier = parse_int(tokens[3], 1, 5)
    if not is_name(pid) or not is_name(name) or tier is None:
        return _err("BAD_ARGS")
    if find_player(state, pid) is not None:
        return _err("DUP_ID")
    if len(state.players) >= MAX_PLAYERS:
        return _err("BAD_ARGS")
    state.players[pid] = {"id": pid, "name": name, "tier": tier}
    return True, ["OK PLAYER " + pid]


def cmd_game(state, tokens):
    if not arity(tokens, 7):
        return _err("BAD_ARGS")
    gid, title = tokens[1], tokens[2]
    minp = parse_int(tokens[3], 1, 8)
    if minp is None:
        return _err("BAD_ARGS")
    maxp = parse_int(tokens[4], minp, 12)
    minutes = parse_int(tokens[5], 10, 600)
    cx = parse_int(tokens[6], 1, 10)
    if not is_name(gid) or not is_name(title) or maxp is None or minutes is None:
        return _err("BAD_ARGS")
    if cx is None:
        return _err("BAD_ARGS")
    if find_game(state, gid) is not None:
        return _err("DUP_ID")
    if len(state.games) >= MAX_GAMES:
        return _err("BAD_ARGS")
    state.games[gid] = {
        "id": gid, "title": title, "minp": minp, "maxp": maxp,
        "minutes": minutes, "complexity": cx,
    }
    return True, ["OK GAME " + gid]


def cmd_join(state, tokens):
    if len(tokens) != 3 and len(tokens) != 4:
        return _err("BAD_ARGS")
    eid, pid = tokens[1], tokens[2]
    pref = 0
    if len(tokens) == 4:
        pref = parse_int(tokens[3], 0, 2)
        if pref is None:
            return _err("BAD_ARGS")
    ev = find_event(state, eid)
    if ev is None:
        return _err("NO_EVENT")
    pl = find_player(state, pid)
    if pl is None:
        return _err("NO_PLAYER")
    if find_attendee(state, eid, pid) is not None:
        return _err("ALREADY_JOINED")
    count = len(party_of(state, eid))
    if count >= ev["capacity"]:
        return _err("EVENT_FULL")
    if len(state.attendees) >= MAX_ATTENDEES:
        return _err("BAD_ARGS")
    add_attendee(state, eid, pid, pref)
    return True, ["OK JOIN %s %s %d" % (eid, pid, count + 1)]


def cmd_leave(state, tokens):
    if not arity(tokens, 3):
        return _err("BAD_ARGS")
    eid, pid = tokens[1], tokens[2]
    ev = find_event(state, eid)
    if ev is None:
        return _err("NO_EVENT")
    if find_attendee(state, eid, pid) is None:
        return _err("NOT_ATTENDEE")
    remove_attendee(state, eid, pid)
    count = len(party_of(state, eid))
    return True, ["OK LEAVE %s %s %d" % (eid, pid, count)]


def cmd_assign(state, tokens):
    if not arity(tokens, 3):
        return _err("BAD_ARGS")
    eid, gid = tokens[1], tokens[2]
    ev = find_event(state, eid)
    if ev is None:
        return _err("NO_EVENT")
    game = find_game(state, gid)
    if game is None:
        return _err("NO_GAME")
    if find_session(state, eid) is not None:
        return _err("SESSION_EXISTS")
    if len(state.sessions) >= MAX_SESSIONS:
        return _err("BAD_ARGS")
    party = len(party_of(state, eid))
    if party < game["minp"] or party > game["maxp"]:
        return _err("GAME_FIT")
    if game["minutes"] > ev["minutes"]:
        return _err("GAME_FIT")
    state.sessions[eid] = {"eid": eid, "gid": gid}
    return True, ["OK ASSIGN %s %s" % (eid, gid)]
