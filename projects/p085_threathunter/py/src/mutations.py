"""State transitions: ADD, UPDATE and DEL with validation and journalling."""

from history import record
from parser import ID_MAX, SCORE_MAX, SCORE_MIN, TS_MAX
import parser
from store import Event

UPDATABLE = ("score", "host", "cat", "ts")


def cmd_add(store, args):
    if len(args) != 5:
        return ["ERR E_CMD"]
    eid = parser.parse_int(args[0], 1, ID_MAX)
    if eid is None:
        return ["ERR E_ID"]
    host = args[1]
    if not parser.valid_host(host):
        return ["ERR E_HOST"]
    cat = args[2]
    if not parser.valid_category(cat):
        return ["ERR E_CAT"]
    score = parser.parse_int(args[3], SCORE_MIN, SCORE_MAX)
    if score is None:
        return ["ERR E_SCORE"]
    ts = parser.parse_int(args[4], 0, TS_MAX)
    if ts is None:
        return ["ERR E_TS"]
    if store.contains(eid):
        return ["ERR E_DUP"]
    event = Event(eid, host, cat, score, ts)
    store.add(event)
    record(store, "remove", event)
    return ["OK ADD " + str(eid)]


def cmd_update(store, args):
    if len(args) != 3:
        return ["ERR E_CMD"]
    eid = parser.parse_int(args[0], 1, ID_MAX)
    if eid is None:
        return ["ERR E_ID"]
    if not store.contains(eid):
        return ["ERR E_NOENT"]
    field = args[1]
    if field not in UPDATABLE:
        return ["ERR E_FIELD"]
    raw = args[2]
    fresh = store.get(eid).clone()
    if field == "score":
        value = parser.parse_int(raw, SCORE_MIN, SCORE_MAX)
        if value is None:
            return ["ERR E_SCORE"]
        fresh.score = value
    elif field == "ts":
        value = parser.parse_int(raw, 0, TS_MAX)
        if value is None:
            return ["ERR E_TS"]
        fresh.ts = value
    elif field == "host":
        if not parser.valid_host(raw):
            return ["ERR E_HOST"]
        fresh.host = raw
    else:
        if not parser.valid_category(raw):
            return ["ERR E_CAT"]
        fresh.cat = raw
    record(store, "restore", store.get(eid))
    store.replace(fresh)
    return ["OK UPDATE " + str(eid)]


def cmd_del(store, args):
    if len(args) != 1:
        return ["ERR E_CMD"]
    eid = parser.parse_int(args[0], 1, ID_MAX)
    if eid is None:
        return ["ERR E_ID"]
    if not store.contains(eid):
        return ["ERR E_NOENT"]
    record(store, "restore", store.get(eid))
    store.remove(eid)
    return ["OK DEL " + str(eid)]
