"""Successful state transitions and undo checkpoints."""

from parser import int_field, parse_args, valid_id, valid_name
from store import MAX_SEGMENTS, Segment


def _geometry_args(args, start):
    lanes, err = int_field(args[start], 1, 8)
    if err:
        return None, err
    length, err = int_field(args[start + 1], 10, 100000)
    if err:
        return None, err
    speed, err = int_field(args[start + 2], 10, 160)
    if err:
        return None, err
    return (lanes, length, speed), None


def mutate_add(store, history, args):
    parsed = parse_args(args, 6)
    if parsed is None:
        return ["ERR SYNTAX"]
    sid, name = parsed[0], parsed[1]
    if not valid_id(sid) or not valid_name(name):
        return ["ERR SYNTAX"]
    geometry, err = _geometry_args(parsed, 2)
    if err:
        return [err]
    if store.has(sid):
        return ["ERR DUP"]
    if store.count() >= MAX_SEGMENTS:
        return ["ERR FULL"]
    lanes, length, speed = geometry
    segment = Segment(sid, name, lanes, length, speed)
    segment.refresh()
    history.record("ADD", store)
    store.add(segment)
    return ["OK ADD %s %d %s" % (sid, segment.score, segment.status)]


def mutate_upd(store, history, args):
    parsed = parse_args(args, 5)
    if parsed is None:
        return ["ERR SYNTAX"]
    sid = parsed[0]
    if not valid_id(sid):
        return ["ERR SYNTAX"]
    segment = store.get(sid)
    if segment is None:
        return ["ERR NOTFOUND"]
    geometry, err = _geometry_args(parsed, 1)
    if err:
        return [err]
    lanes, length, speed = geometry
    history.record("UPD", store)
    segment.lanes = lanes
    segment.length = length
    segment.speed = speed
    segment.refresh()
    return ["OK UPD %s %d %s" % (sid, segment.score, segment.status)]


def mutate_del(store, history, args):
    parsed = parse_args(args, 2)
    if parsed is None:
        return ["ERR SYNTAX"]
    sid = parsed[0]
    if not valid_id(sid):
        return ["ERR SYNTAX"]
    if not store.has(sid):
        return ["ERR NOTFOUND"]
    history.record("DEL", store)
    store.remove(sid)
    return ["OK DEL %s" % sid]


def mutate_obs(store, history, args):
    parsed = parse_args(args, 5)
    if parsed is None:
        return ["ERR SYNTAX"]
    sid = parsed[0]
    if not valid_id(sid):
        return ["ERR SYNTAX"]
    segment = store.get(sid)
    if segment is None:
        return ["ERR NOTFOUND"]
    volume, err = int_field(parsed[1], 0, 120000)
    if err:
        return [err]
    occupancy, err = int_field(parsed[2], 0, 10000)
    if err:
        return [err]
    incidents, err = int_field(parsed[3], 0, 5)
    if err:
        return [err]
    history.record("OBS", store)
    segment.volume = volume
    segment.occupancy = occupancy
    segment.incidents = incidents
    segment.refresh()
    line = "OK OBS %s %d %s %d" % (sid, segment.score,
                                     segment.status, segment.delay)
    return [line]
