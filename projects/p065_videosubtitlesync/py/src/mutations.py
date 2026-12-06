"""State transitions for tracks and cue insertion with invariant checks."""

from parser import arity, parse_bounded, parse_ident
from store import MAX_OFFSET, MIN_BP, MAX_BP, DROPPED, Cue, effective_duration

HASH_MIN = 1
HASH_MAX = 1000000000
TIME_MAX = 1000000000
OFFSET_LIMIT = 1000000


def do_load(store, log, args):
    if not arity(args, 4):
        return "ERR ARGS"
    tid = parse_ident(args[0])
    video_hash = parse_bounded(args[1], HASH_MIN, HASH_MAX)
    fps = parse_bounded(args[2], 1, 120)
    cap = parse_bounded(args[3], 0, 2000)
    if tid is None or video_hash is None or fps is None or cap is None:
        return "ERR ARGS"
    if tid in store.tracks:
        return "ERR DUP"
    track = store.acquire(tid, video_hash, fps, cap)
    if track is None:
        return "ERR CAP"
    log.push("load", tid, 0, 0)
    return "OK " + tid


def do_cue(store, log, args):
    if not arity(args, 4):
        return "ERR ARGS"
    tid = parse_ident(args[0])
    start = parse_bounded(args[1], 0, TIME_MAX)
    end = parse_bounded(args[2], 1, TIME_MAX)
    text = parse_bounded(args[3], HASH_MIN, HASH_MAX)
    if tid is None or start is None or end is None or text is None:
        return "ERR ARGS"
    if start >= end:
        return "ERR RANGE"
    track = store.find(tid)
    if track is None:
        return "ERR NOENT"
    if track.room_left() <= 0:
        return "ERR CAP"
    track.cues.append(Cue(start, end, text))
    log.push("cue", tid, 0, 0)
    return "OK " + str(len(track.cues))


def do_shift(store, log, args):
    if not arity(args, 2):
        return "ERR ARGS"
    tid = parse_ident(args[0])
    delta = parse_bounded(args[1], -OFFSET_LIMIT, OFFSET_LIMIT)
    if tid is None or delta is None:
        return "ERR ARGS"
    track = store.find(tid)
    if track is None:
        return "ERR NOENT"
    total = track.offset + delta
    if total < -MAX_OFFSET or total > MAX_OFFSET:
        return "ERR RANGE"
    previous = track.offset
    track.offset = total
    log.push("shift", tid, previous, track.bp)
    return "OK " + str(total)


def do_drift(store, log, args):
    if not arity(args, 2):
        return "ERR ARGS"
    tid = parse_ident(args[0])
    factor = parse_bounded(args[1], MIN_BP, MAX_BP)
    if tid is None or factor is None:
        return "ERR ARGS"
    track = store.find(tid)
    if track is None:
        return "ERR NOENT"
    if track.bp == factor:
        return "OK " + str(factor)
    previous = track.bp
    track.bp = factor
    log.push("drift", tid, track.offset, previous)
    return "OK " + str(factor)


def do_drop(store, log, args):
    if not arity(args, 1):
        return "ERR ARGS"
    tid = parse_ident(args[0])
    if tid is None:
        return "ERR ARGS"
    track = store.find(tid)
    if track is None:
        return "ERR NOENT"
    track.state = DROPPED
    log.push("drop", tid, 0, 0)
    return "OK " + str(store.active_count())


def summarize_track(track):
    total = 0
    for cue in track.cues:
        total += effective_duration(track, cue)
    return total
