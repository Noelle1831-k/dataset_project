"""State transitions that preserve store invariants."""

from parser import parse_active, parse_int, parse_pattern, valid_id, valid_instrument
from store import Track


def do_add(store, history, args):
    if len(args) != 3:
        return "ERR ARGS"
    track_id, instrument, pattern_token = args
    if not valid_id(track_id):
        return "ERR ID"
    if store.has(track_id):
        return "ERR EXISTS"
    if store.is_full():
        return "ERR FULL"
    if not valid_instrument(instrument):
        return "ERR INSTRUMENT"
    parsed = parse_pattern(pattern_token)
    if parsed is None:
        return "ERR PATTERN"
    steps, beats = parsed
    track = Track(track_id, instrument.lower(), pattern_token, beats)
    store.put(track)
    history.push_remove(track_id)
    return "OK ADD %s %d %d" % (track_id, beats, track.bars)


def do_set(store, history, args):
    if len(args) != 3:
        return "ERR ARGS"
    track_id, field, value = args
    track = store.get(track_id)
    if track is None:
        return "ERR NOID"
    field = field.lower()
    old = track.copy()
    if field == "gain":
        gain = parse_int(value, 0, 100)
        if gain is None:
            return "ERR VALUE"
        track.gain = gain
    elif field == "active":
        active = parse_active(value)
        if active is None:
            return "ERR VALUE"
        track.active = active
    elif field == "instrument":
        if not valid_instrument(value):
            return "ERR VALUE"
        track.instrument = value.lower()
    elif field == "pattern":
        parsed = parse_pattern(value)
        if parsed is None:
            return "ERR VALUE"
        track.pattern = value
        track.beats = parsed[1]
        track.bars = (parsed[1] + 3) // 4
    else:
        return "ERR FIELD"
    history.push_restore(old)
    return "OK SET %s %s" % (track_id, field)


def do_del(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    track_id = args[0]
    track = store.get(track_id)
    if track is None:
        return "ERR NOID"
    store.remove(track_id)
    history.push_restore(track)
    return "OK DEL %s" % track_id


def do_tempo(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    bpm = parse_int(args[0], 40, 300)
    if bpm is None:
        return "ERR RANGE"
    old = store.tempo
    store.tempo = bpm
    history.push_tempo(old)
    return "OK TEMPO %d" % bpm
