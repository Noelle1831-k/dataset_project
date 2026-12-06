"""Aggregate statistics and integer-only report formatting."""

from parser import arity, parse_ident
from store import effective_start, effective_end, effective_duration


def collect_metrics(track):
    count = len(track.cues)
    if count == 0:
        return None
    total_start = 0
    total_dur = 0
    min_start = effective_start(track, track.cues[0])
    max_end = effective_end(track, track.cues[0])
    for cue in track.cues:
        es = effective_start(track, cue)
        ee = effective_end(track, cue)
        total_start += es
        total_dur += effective_duration(track, cue)
        if es < min_start:
            min_start = es
        if ee > max_end:
            max_end = ee
    mean_start = total_start // count
    mean_dur = total_dur // count
    outliers = 0
    threshold = mean_dur * 2
    for cue in track.cues:
        if effective_duration(track, cue) > threshold:
            outliers += 1
    return count, min_start, max_end, mean_start, outliers


def format_stats(track):
    metrics = collect_metrics(track)
    if metrics is None:
        return "STATS 0 0 0 0 0"
    count, min_start, max_end, mean_start, outliers = metrics
    body = "STATS " + str(count) + " " + str(min_start) + " " + str(max_end)
    body += " " + str(mean_start) + " " + str(outliers)
    return body


def do_stats(store, args):
    if not arity(args, 1):
        return ["ERR ARGS"]
    tid = parse_ident(args[0])
    if tid is None:
        return ["ERR ARGS"]
    track = store.find(tid)
    if track is None:
        return ["ERR NOENT"]
    return [format_stats(track)]


def total_timeline(store):
    acc = 0
    for track in store.active_tracks():
        for cue in track.cues:
            acc += effective_duration(track, cue)
    return acc
