"""Deterministic multi-key ranking of subtitle tracks."""

from parser import arity, parse_bounded
from store import effective_duration


def score_track(track):
    cues = len(track.cues)
    total = 0
    for cue in track.cues:
        total += effective_duration(track, cue)
    return cues, total


def rank_tracks(tracks):
    rows = []
    for track in tracks:
        cues, total = score_track(track)
        rows.append((track.tid, cues, total))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows


def do_top(store, args):
    if not arity(args, 1):
        return ["ERR ARGS"]
    limit = parse_bounded(args[0], 1, 100)
    if limit is None:
        return ["ERR ARGS"]
    rows = rank_tracks(store.active_tracks())
    picked = rows[:limit]
    lines = ["TOP " + str(len(picked))]
    for tid, cues, total in picked:
        lines.append("T " + tid + " " + str(cues) + " " + str(total))
    lines.append("END")
    return lines


def best_track(store):
    rows = rank_tracks(store.active_tracks())
    if not rows:
        return None
    return rows[0]
