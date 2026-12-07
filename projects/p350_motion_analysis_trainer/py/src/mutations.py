"""Create / update / delete state transitions with invariant checks."""

from parser import MAX_RECORDS, valid_athlete
from store import Record


def add_record(store, history, rid, athlete, sport, score, frames):
    if not valid_athlete(athlete):
        return "ERR ARGS"
    if store.contains(rid):
        return "ERR DUP_ID"
    if store.size() >= MAX_RECORDS:
        return "ERR STATE"
    rec = Record(rid, athlete, sport, score, frames)
    if not store.insert(rec):
        return "ERR STATE"
    history.push_delete(rid)
    return "OK ADD %d" % rid


def update_record(store, history, rid, score, frames):
    rec = store.get(rid)
    if rec is None:
        return "ERR NOT_FOUND"
    previous_score = rec.score
    previous_frames = rec.frames
    history.push_update(rid, previous_score, previous_frames)
    rec.score = score
    rec.frames = frames
    return "OK UPDATE %d" % rid


def delete_record(store, history, rid):
    rec = store.get(rid)
    if rec is None:
        return "ERR NOT_FOUND"
    history.push_add(rec.clone())
    store.remove(rid)
    return "OK DEL %d" % rid
