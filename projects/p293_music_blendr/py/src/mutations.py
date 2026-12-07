"""Create, update, delete and blend state transitions."""

from parser import field_bounds, in_range, parse_int, valid_field, valid_id
from store import Track

FADE_MAX = 600000


def load_track(store, args):
    """LOAD <id> <bpm> <pitch> <gain> <dur>"""
    if len(args) != 5:
        return ("ERR SYNTAX", None)
    track_id = args[0]
    if not valid_id(track_id):
        return ("ERR ARG", None)
    numbers = [parse_int(args[i]) for i in range(1, 5)]
    fields = ("bpm", "pitch", "gain", "dur")
    for i in range(4):
        bounds = field_bounds(fields[i])
        if not in_range(numbers[i], bounds[0], bounds[1]):
            return ("ERR RANGE", None)
    if store.has(track_id):
        return ("ERR DUP", None)
    if store.is_full():
        return ("ERR LIMIT", None)
    track = Track(track_id, numbers[0], numbers[1], numbers[2], numbers[3])
    store.put(track)
    return (None, track)


def set_track(store, args):
    """SET <id> <field> <value>"""
    if len(args) != 3:
        return ("ERR SYNTAX", None)
    track_id = args[0]
    if not valid_id(track_id):
        return ("ERR ARG", None)
    field = args[1]
    if not valid_field(field):
        return ("ERR ARG", None)
    value = parse_int(args[2])
    bounds = field_bounds(field)
    if not in_range(value, bounds[0], bounds[1]):
        return ("ERR RANGE", None)
    track = store.get(track_id)
    if track is None:
        return ("ERR UNKNOWN", None)
    return (None, (track, field, value))


def delete_track(store, args):
    """DEL <id>"""
    if len(args) != 1:
        return ("ERR SYNTAX", None)
    track_id = args[0]
    if not valid_id(track_id):
        return ("ERR ARG", None)
    track = store.get(track_id)
    if track is None:
        return ("ERR UNKNOWN", None)
    return (None, track)


def blend_tracks(store, args):
    """BLEND <out> <a> <b> <fade_ms>"""
    if len(args) != 4:
        return ("ERR SYNTAX", None)
    out_id = args[0]
    left_id = args[1]
    right_id = args[2]
    if not valid_id(out_id) or not valid_id(left_id) or not valid_id(right_id):
        return ("ERR ARG", None)
    if store.has(out_id):
        return ("ERR DUP", None)
    left = store.get(left_id)
    right = store.get(right_id)
    if left is None or right is None:
        return ("ERR UNKNOWN", None)
    fade = parse_int(args[3])
    if fade is None:
        return ("ERR ARG", None)
    if fade < 0 or fade > FADE_MAX:
        return ("ERR RANGE", None)
    total = left.dur + right.dur
    span = left.dur + right.dur
    bpm = (left.bpm * left.dur + right.bpm * right.dur) // span
    gain = (left.gain * left.dur + right.gain * right.dur) // span
    dur = total - fade
    if dur < 100:
        dur = 100
    if store.is_full():
        return ("ERR LIMIT", None)
    track = Track(out_id, bpm, left.pitch, gain, dur)
    return (None, track)
