"""State transitions for player profiles and booked sessions."""

from parser import (CLOCK_MAX, SKILL_HIGH, SKILL_LOW, in_range,
                    normalize_sport, parse_int, valid_id, valid_sport)
from store import MAX_SESSIONS
from history import make_add, make_book, make_delete, make_update


def _window_from(toks, at):
    """Return ((start, end), "") or (None, error_code) after a full range check."""
    start = parse_int(toks[at])
    end = parse_int(toks[at + 1])
    if not in_range(start, 0, CLOCK_MAX - 1) or not in_range(end, 1, CLOCK_MAX):
        return None, "ERR BAD_ARG"
    if start >= end:
        return None, "ERR BAD_WINDOW"
    return (start, end), ""


def apply_add(store, history, toks):
    if len(toks) != 6:
        return "ERR BAD_ARG"
    pid = toks[1]
    if not valid_id(pid):
        return "ERR BAD_ID"
    sport = normalize_sport(toks[2])
    if not valid_sport(sport):
        return "ERR BAD_SPORT"
    skill = parse_int(toks[3])
    if not in_range(skill, SKILL_LOW, SKILL_HIGH):
        return "ERR BAD_ARG"
    window, error = _window_from(toks, 4)
    if window is None:
        return error
    if store.find(pid) is not None:
        return "ERR DUP_ID"
    player = store.add_player(pid, sport, skill, window[0], window[1])
    if player is None:
        return "ERR CAPACITY"
    history.push(make_add(pid))
    return "OK ADDED " + pid


def apply_update(store, history, toks):
    if len(toks) < 4:
        return "ERR BAD_ARG"
    pid = toks[1]
    player = store.find(pid)
    if player is None:
        if not valid_id(pid):
            return "ERR BAD_ID"
        return "ERR NO_ID"
    field = toks[2].lower()
    if field == "skill":
        if len(toks) != 4:
            return "ERR BAD_ARG"
        value = parse_int(toks[3])
        if not in_range(value, SKILL_LOW, SKILL_HIGH):
            return "ERR BAD_ARG"
        entry = make_update(pid, "skill", player.skill, "", 0, 0)
        player.skill = value
    elif field == "sport":
        if len(toks) != 4:
            return "ERR BAD_ARG"
        sport = normalize_sport(toks[3])
        if not valid_sport(sport):
            return "ERR BAD_SPORT"
        entry = make_update(pid, "sport", 0, player.sport, 0, 0)
        player.sport = sport
    elif field == "window":
        if len(toks) != 5:
            return "ERR BAD_ARG"
        window, error = _window_from(toks, 3)
        if window is None:
            return error
        entry = make_update(pid, "window", 0, "", player.start, player.end)
        player.start = window[0]
        player.end = window[1]
    else:
        return "ERR BAD_FIELD"
    history.push(entry)
    return "OK UPDATED " + pid + " " + field


def apply_delete(store, history, toks):
    if len(toks) != 2:
        return "ERR BAD_ARG"
    pid = toks[1]
    if not valid_id(pid):
        return "ERR BAD_ID"
    player = store.find(pid)
    if player is None:
        return "ERR NO_ID"
    history.push(make_delete(player))
    cancelled = store.remove_player(pid)
    return "OK DELETED " + pid + " " + str(cancelled)


def apply_book(store, history, toks):
    if len(toks) != 5:
        return "ERR BAD_ARG"
    first = toks[1]
    second = toks[2]
    if not valid_id(first) or not valid_id(second):
        return "ERR BAD_ID"
    if first == second:
        return "ERR SAME_ID"
    window, error = _window_from(toks, 3)
    if window is None:
        return error
    start = window[0]
    end = window[1]
    player_a = store.find(first)
    if player_a is None:
        return "ERR NO_ID"
    player_b = store.find(second)
    if player_b is None:
        return "ERR NO_ID"
    if player_a.sport != player_b.sport:
        return "ERR SPORT_MISMATCH"
    if not player_a.covers(start, end) or not player_b.covers(start, end):
        return "ERR AVAILABILITY"
    for session in store.sessions:
        if not session.touches(first) and not session.touches(second):
            continue
        if session.clashes(start, end):
            return "ERR CONFLICT"
    if len(store.sessions) >= MAX_SESSIONS:
        return "ERR CAPACITY"
    sid = store.add_session(first, second, start, end)
    if sid < 0:
        return "ERR CAPACITY"
    player_a.games += 1
    player_b.games += 1
    history.push(make_book(sid, first, second))
    return "OK BOOKED " + str(sid)
