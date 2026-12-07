"""State transitions for ADD, OBS and DEL plus history recording."""

from parser import MAX_ID, MAX_LANES, parse_bounded, parse_class, valid_name
from store import Segment


def cmd_add(store, hist, tokens):
    sid, err = parse_bounded(tokens[1], 1, MAX_ID)
    if err is not None:
        return err
    if not valid_name(tokens[2]):
        return "ERR TYPE"
    cls = parse_class(tokens[3])
    if cls is None:
        return "ERR TYPE"
    lanes, err = parse_bounded(tokens[4], 1, MAX_LANES)
    if err is not None:
        return err
    length_m, err = parse_bounded(tokens[5], 10, 100000)
    if err is not None:
        return err
    if store.contains(sid):
        return "ERR DUP"
    if not store.has_room():
        return "ERR FULL"
    seg = Segment(sid, tokens[2], cls, lanes, length_m)
    store.add(seg)
    hist.record_add(sid)
    return "OK ADD %d" % sid


def cmd_obs(store, hist, tokens):
    sid, err = parse_bounded(tokens[1], 1, MAX_ID)
    if err is not None:
        return err
    if not store.contains(sid):
        return "ERR NOTFOUND"
    hour, err = parse_bounded(tokens[2], 0, 23)
    if err is not None:
        return err
    vehicles, err = parse_bounded(tokens[3], 0, 100000)
    if err is not None:
        return err
    speed, err = parse_bounded(tokens[4], 0, 200)
    if err is not None:
        return err
    occ, err = parse_bounded(tokens[5], 0, 10000)
    if err is not None:
        return err
    seg = store.get(sid)
    prev = seg.put(hour, vehicles, speed, occ)
    hist.record_obs(sid, hour, prev)
    return "OK OBS %d %d %d" % (sid, hour, vehicles)


def cmd_del(store, hist, tokens):
    sid, err = parse_bounded(tokens[1], 1, MAX_ID)
    if err is not None:
        return err
    if not store.contains(sid):
        return "ERR NOTFOUND"
    seg = store.get(sid)
    hist.record_del(seg)
    store.remove(sid)
    return "OK DEL %d" % sid


def cmd_undo(store, hist):
    kind = hist.undo(store)
    if kind is None:
        return "ERR EMPTY"
    return "OK UNDO %s" % kind
