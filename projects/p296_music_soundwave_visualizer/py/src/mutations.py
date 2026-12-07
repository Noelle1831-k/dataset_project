"""Create, append, view-configure and delete state transitions."""
import history
from parser import in_range, parse_int, valid_id, valid_style, valid_title
from store import (
    MAX_PUSH,
    MAX_SAMPLES,
    add_track,
    amplitude_ok,
    drop_track,
    get_track,
    has_track,
    make_track,
)


def op_def(store, hist, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    tid, title, rate_tok, style = args
    if not valid_id(tid) or not valid_title(title) or not valid_style(style):
        return "ERR ARG"
    rate = parse_int(rate_tok)
    if not in_range(rate, 8000, 192000):
        return "ERR ARG"
    if has_track(store, tid):
        return "ERR DUPLICATE"
    if not add_track(store, make_track(tid, title, rate, style)):
        return "ERR FULL"
    history.record_def(hist, tid)
    return "OK DEF " + tid


def op_push(store, hist, args):
    if len(args) < 2 or len(args) > MAX_PUSH + 1:
        return "ERR SYNTAX"
    tid = args[0]
    values = []
    for tok in args[1:]:
        value = parse_int(tok)
        if value is None:
            return "ERR ARG"
        values.append(value)
    for value in values:
        if not amplitude_ok(value):
            return "ERR RANGE"
    track = get_track(store, tid)
    if track is None:
        return "ERR NOT_FOUND"
    if len(track["samples"]) + len(values) > MAX_SAMPLES:
        return "ERR FULL"
    prev = len(track["samples"])
    track["samples"].extend(values)
    history.record_push(hist, tid, prev)
    return "OK PUSH %s %d %d" % (tid, len(values), len(track["samples"]))


def op_view(store, hist, args):
    if len(args) != 4:
        return "ERR SYNTAX"
    tid = args[0]
    zoom = parse_int(args[1])
    pan = parse_int(args[2])
    rot = parse_int(args[3])
    if not in_range(zoom, 100, 1600) or not in_range(pan, 0, 100000):
        return "ERR RANGE"
    if not in_range(rot, -180, 180):
        return "ERR RANGE"
    track = get_track(store, tid)
    if track is None:
        return "ERR NOT_FOUND"
    history.record_view(hist, tid, track["zoom"], track["pan"], track["rot"])
    track["zoom"] = zoom
    track["pan"] = pan
    track["rot"] = rot
    return "OK VIEW %s %d %d %d" % (tid, zoom, pan, rot)


def op_drop(store, hist, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    tid = args[0]
    track = get_track(store, tid)
    if track is None:
        return "ERR NOT_FOUND"
    history.record_drop(hist, track)
    drop_track(store, tid)
    return "OK DROP " + tid
