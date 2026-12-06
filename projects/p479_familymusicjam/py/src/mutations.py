"""Create/update/delete state transitions for FamilyMusicJam clips."""

from parser import (
    ERR_ARG,
    ERR_DUP,
    ERR_MISSING,
    ERR_RANGE,
    ERR_SYNTAX,
    is_instrument,
    is_field,
    parse_bounded,
    parse_int,
    valid_id,
)
from store import DEFAULT_MUTED, DEFAULT_VOLUME, make_track


def field_value(field, tok):
    """Return (error_code_or_None, normalized_value)."""
    if field == "instrument":
        if is_instrument(tok):
            return None, tok.lower()
        return ERR_ARG, None
    if field == "muted":
        low, high = 0, 1
    elif field == "tempo":
        low, high = 40, 240
    elif field == "start":
        low, high = 0, 120000
    elif field == "duration":
        low, high = 100, 30000
    elif field == "volume":
        low, high = 0, 100
    else:
        return ERR_ARG, None
    val = parse_int(tok)
    if val is None:
        return ERR_ARG, None
    if val < low or val > high:
        return ERR_RANGE, None
    return None, val


def do_add(store, hist, tokens):
    if len(tokens) < 6 or len(tokens) > 8:
        return ["ERR " + ERR_SYNTAX]
    tid = tokens[1]
    if not valid_id(tid):
        return ["ERR " + ERR_ARG]
    if not is_instrument(tokens[2]):
        return ["ERR " + ERR_ARG]
    tempo = parse_bounded(tokens[3], 40, 240)
    start = parse_bounded(tokens[4], 0, 120000)
    dur = parse_bounded(tokens[5], 100, 30000)
    if tempo is None or start is None or dur is None:
        return ["ERR " + ERR_RANGE]
    volume = DEFAULT_VOLUME
    muted = DEFAULT_MUTED
    if len(tokens) >= 7:
        volume = parse_bounded(tokens[6], 0, 100)
        if volume is None:
            return ["ERR " + ERR_RANGE]
    if len(tokens) >= 8:
        muted = parse_bounded(tokens[7], 0, 1)
        if muted is None:
            return ["ERR " + ERR_RANGE]
    if store.get(tid) is not None:
        return ["ERR " + ERR_DUP]
    track = make_track(tid, tokens[2].lower(), tempo, start, dur, volume, muted)
    store.add(track)
    hist.push({"op": "ADD", "id": tid})
    return ["OK ADD " + tid]


def do_set(store, hist, tokens):
    if len(tokens) != 4:
        return ["ERR " + ERR_SYNTAX]
    tid = tokens[1]
    if not valid_id(tid):
        return ["ERR " + ERR_ARG]
    field = tokens[2].lower()
    if not is_field(field):
        return ["ERR " + ERR_ARG]
    track = store.get(tid)
    if track is None:
        return ["ERR " + ERR_MISSING]
    err, value = field_value(field, tokens[3])
    if err is not None:
        return ["ERR " + err]
    previous = track[field]
    track[field] = value
    hist.push({"op": "SET", "id": tid, "field": field, "prev": previous})
    return ["OK SET " + tid]


def do_del(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR " + ERR_SYNTAX]
    tid = tokens[1]
    if not valid_id(tid):
        return ["ERR " + ERR_ARG]
    track = store.remove(tid)
    if track is None:
        return ["ERR " + ERR_MISSING]
    hist.push({"op": "DEL", "id": tid, "track": track})
    return ["OK DEL " + tid]
