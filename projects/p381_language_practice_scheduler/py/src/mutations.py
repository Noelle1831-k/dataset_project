"""State transitions for sessions: create, log, update and delete."""
from store import MAX_LOGGED, build_session


def apply_add(store, payload):
    sid, skill, minutes, priority = payload
    if store.has(sid):
        return ("ERR DUP", None)
    session = build_session(payload)
    store.put(session)
    return ("OK ADD " + sid, {"op": "ADD", "sid": sid})


def apply_log(store, payload):
    sid, minutes = payload
    session = store.get(sid)
    if session is None:
        return ("ERR NOTFOUND", None)
    room = MAX_LOGGED - session.logged
    delta = minutes if minutes < room else room
    session.logged = session.logged + delta
    message = "OK LOG " + sid + " " + str(session.logged)
    return (message, {"op": "LOG", "sid": sid, "delta": delta})


def apply_upd(store, payload):
    sid, minutes, priority = payload
    session = store.get(sid)
    if session is None:
        return ("ERR NOTFOUND", None)
    inverse = {
        "op": "UPD",
        "sid": sid,
        "minutes": session.minutes,
        "priority": session.priority,
    }
    session.minutes = minutes
    session.priority = priority
    message = "OK UPD " + sid + " " + str(minutes) + " " + str(priority)
    return (message, inverse)


def apply_del(store, payload):
    sid = payload
    session = store.get(sid)
    if session is None:
        return ("ERR NOTFOUND", None)
    store.drop(sid)
    return ("OK DEL " + sid, {"op": "DEL", "sid": sid, "session": session.snapshot()})


def dispatch_mutation(store, command, payload):
    if command == "ADD":
        return apply_add(store, payload)
    if command == "LOG":
        return apply_log(store, payload)
    if command == "UPD":
        return apply_upd(store, payload)
    return apply_del(store, payload)
