"""State transitions for tracks, recording inverse information for undo."""

from store import Track
from parser import parse_track_args, parse_id


def add_track(store, history, args):
    if len(args) != 6:
        return "ERR ARGS"
    fields = parse_track_args(args)
    if fields is None:
        return "ERR RANGE"
    if store.has(fields[0]):
        return "ERR EXISTS"
    track = Track(*fields)
    store.add(track)
    history.record("ADD", track.id, None)
    return track


def update_track(store, history, args):
    if len(args) != 6:
        return "ERR ARGS"
    fields = parse_track_args(args)
    if fields is None:
        return "ERR RANGE"
    old = store.get(fields[0])
    if old is None:
        return "ERR NOT_FOUND"
    before = old.copy()
    old.bpm = fields[1]
    old.energy = fields[2]
    old.acoustic = fields[3]
    old.valence = fields[4]
    old.duration = fields[5]
    history.record("UPDATE", old.id, before)
    return old


def delete_track(store, history, args):
    if len(args) != 1:
        return "ERR ARGS"
    track_id = parse_id(args[0])
    if track_id is None:
        return "ERR RANGE"
    old = store.get(track_id)
    if old is None:
        return "ERR NOT_FOUND"
    before = old.copy()
    store.remove(track_id)
    history.record("DEL", track_id, before)
    return track_id
