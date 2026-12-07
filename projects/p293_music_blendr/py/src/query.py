"""Predicate filtering, range scans and listing output."""

from parser import parse_int, in_range

LIST_LO_MIN = 0
LIST_HI_MAX = 1000


def parse_range(args):
    """Validate LIST <lo_bpm> <hi_bpm>; returns (err, (lo, hi))."""
    if len(args) != 2:
        return ("ERR SYNTAX", (0, 0))
    lo = parse_int(args[0])
    hi = parse_int(args[1])
    if not in_range(lo, LIST_LO_MIN, LIST_HI_MAX):
        return ("ERR RANGE", (0, 0))
    if not in_range(hi, LIST_LO_MIN, LIST_HI_MAX):
        return ("ERR RANGE", (0, 0))
    if lo > hi:
        return ("ERR RANGE", (0, 0))
    return (None, (lo, hi))


def matches(track, lo, hi):
    return track.bpm >= lo and track.bpm <= hi


def scan(store, lo, hi):
    """Return matching tracks ordered by ascending id."""
    selected = []
    for track_id in store.ids():
        track = store.get(track_id)
        if track is None:
            continue
        if not matches(track, lo, hi):
            continue
        selected.append(track)
    return selected


def render_list(tracks):
    lines = ["LIST %d" % (len(tracks),)]
    for track in tracks:
        lines.append("%s %d %d %d %d" % (
            track.id, track.bpm, track.pitch, track.gain, track.dur))
    return lines
