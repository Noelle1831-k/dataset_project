"""Create/update state transitions with validation and invariant guards."""

from parser import check_arity, parse_bounded, valid_id
from store import Segment


def cmd_add(store, undo, tokens):
    """ADD <id> <from> <to> <length> <capacity>."""
    if not check_arity(tokens, 6):
        return "ERR ARG"
    sid = tokens[1]
    frm = tokens[2]
    to = tokens[3]
    if not valid_id(sid) or not valid_id(frm) or not valid_id(to):
        return "ERR BADID"
    length = parse_bounded(tokens[4], 1, 1000000)
    capacity = parse_bounded(tokens[5], 1, 1000000)
    if length is None or capacity is None:
        return "ERR RANGE"
    if store.get(sid) is not None:
        return "ERR DUP"
    if store.full():
        return "ERR CAP"
    segment = Segment(sid, frm, to, length, capacity)
    undo.push(store)
    store.insert(segment)
    return "OK ADD " + sid


def cmd_obs(store, undo, tokens):
    """OBS <id> <hour> <flow>."""
    if not check_arity(tokens, 4):
        return "ERR ARG"
    sid = tokens[1]
    if not valid_id(sid):
        return "ERR BADID"
    segment = store.get(sid)
    if segment is None:
        return "ERR NOID"
    hour = parse_bounded(tokens[2], 0, 23)
    flow = parse_bounded(tokens[3], 0, 100000)
    if hour is None or flow is None:
        return "ERR RANGE"
    undo.push(store)
    segment.add_observation(hour, flow)
    store.obs_total += 1
    return "OK OBS " + sid


def cmd_inc(store, undo, tokens):
    """INC <id> <hour> <severity>."""
    if not check_arity(tokens, 4):
        return "ERR ARG"
    sid = tokens[1]
    if not valid_id(sid):
        return "ERR BADID"
    segment = store.get(sid)
    if segment is None:
        return "ERR NOID"
    hour = parse_bounded(tokens[2], 0, 23)
    severity = parse_bounded(tokens[3], 1, 5)
    if hour is None or severity is None:
        return "ERR RANGE"
    if len(segment.incidents) >= 32:
        return "ERR CAP"
    undo.push(store)
    segment.incidents.append((hour, severity))
    store.inc_total += 1
    return "OK INC " + sid
