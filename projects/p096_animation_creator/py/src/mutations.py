"""Create, keyframe and delete transitions with undo recording."""

from parser import (
    is_digit_token,
    parse_id,
    parse_frame,
    parse_coord,
    valid_name,
    kind_code,
    ease_code,
)
from store import MAX_KEYS, Track, insert_key


def cmd_def(store, undo, args):
    if len(args) != 3:
        return "ERR ARG"
    if not is_digit_token(args[0]):
        return "ERR TYPE"
    tid = parse_id(args[0])
    if tid is None:
        return "ERR ID"
    if not valid_name(args[1]):
        return "ERR NAME"
    if kind_code(args[2]) < 0:
        return "ERR KIND"
    if store.find(tid) is not None:
        return "ERR DUP"
    track = Track(tid, args[1], args[2])
    if not store.add(track):
        return "ERR FULL"
    undo.record({"op": "def", "id": tid})
    return "OK DEF %d" % tid


def cmd_key(store, undo, args):
    if len(args) != 5:
        return "ERR ARG"
    for tok in args[:4]:
        if not is_digit_token(tok):
            return "ERR TYPE"
    tid = parse_id(args[0])
    if tid is None:
        return "ERR ID"
    frame = parse_frame(args[1])
    if frame is None:
        return "ERR FRAME"
    x = parse_coord(args[2])
    y = parse_coord(args[3])
    if x is None or y is None:
        return "ERR RANGE"
    ease = ease_code(args[4])
    if ease < 0:
        return "ERR EASE"
    track = store.find(tid)
    if track is None:
        return "ERR NOTFOUND"
    count = track.key_count()
    if count >= MAX_KEYS:
        return "ERR FULL"
    if not insert_key(track, frame, x, y, ease):
        return "ERR FRAME"
    undo.record({"op": "key", "id": tid, "frame": frame})
    return "OK KEY %d %d %d" % (tid, frame, count + 1)


def cmd_del(store, undo, args):
    if len(args) != 1:
        return "ERR ARG"
    if not is_digit_token(args[0]):
        return "ERR TYPE"
    tid = parse_id(args[0])
    if tid is None:
        return "ERR ID"
    index = store.find_index(tid)
    if index < 0:
        return "ERR NOTFOUND"
    track = store.remove_at(index)
    undo.record({"op": "del", "track": track})
    return "OK DEL %d %d" % (tid, track.key_count())
