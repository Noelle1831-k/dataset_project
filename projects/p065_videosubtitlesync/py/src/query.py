"""Filtered range scans over synchronized cue timelines."""

from parser import arity, parse_bounded, parse_ident
from store import effective_start, effective_end


TIME_MAX = 1000000000


class CueView:
    __slots__ = ("index", "start", "end", "text")

    def __init__(self, index, start, end, text):
        self.index = index
        self.start = start
        self.end = end
        self.text = text


def build_views(track):
    views = []
    index = 0
    for cue in track.cues:
        es = effective_start(track, cue)
        ee = effective_end(track, cue)
        views.append(CueView(index, es, ee, cue.text))
        index += 1
    return views


def select_range(views, from_ms, to_ms):
    picked = []
    for view in views:
        if view.start > to_ms:
            continue
        if view.end < from_ms:
            continue
        picked.append(view)
    return picked


def sort_views(views):
    ordered = sorted(views, key=lambda v: (v.start, v.end, v.index))
    return ordered


def do_query(store, args):
    if not arity(args, 3):
        return ["ERR ARGS"]
    tid = parse_ident(args[0])
    from_ms = parse_bounded(args[1], 0, TIME_MAX)
    to_ms = parse_bounded(args[2], 0, TIME_MAX)
    if tid is None or from_ms is None or to_ms is None:
        return ["ERR ARGS"]
    if from_ms > to_ms:
        return ["ERR RANGE"]
    track = store.find(tid)
    if track is None:
        return ["ERR NOENT"]
    views = build_views(track)
    picked = sort_views(select_range(views, from_ms, to_ms))
    lines = ["QUERY " + str(len(picked))]
    for view in picked:
        lines.append("CUE " + str(view.index) + " " + str(view.start) + " " + str(view.end) + " " + str(view.text))
    lines.append("END")
    return lines
