"""Listing, ordered scans and predicate matching over caption segments."""

import parser
import store


def ordered(st, vid):
    if vid is None:
        return None
    video = store.get_video(st, vid)
    if video is None:
        return None
    return store.sorted_segments(video)


def seg_lines(segments):
    lines = []
    for seg in segments:
        lines.append("SEG %d %d %d %s" % (seg.sid, seg.start, seg.end, seg.text))
    return lines


def handle_list(st, rest):
    parts = rest.split()
    if len(parts) != 1:
        return ["ERR ARGS"]
    segments = ordered(st, parser.parse_name(parts[0]))
    if segments is None:
        return ["ERR NOVID"]
    return ["OK LIST %d" % len(segments)] + seg_lines(segments)


def handle_find(st, rest):
    parts = rest.split(None, 1)
    if len(parts) != 2:
        return ["ERR ARGS"]
    vid = parser.parse_name(parts[0])
    segments = ordered(st, vid)
    if segments is None:
        return ["ERR NOVID"]
    needle = " ".join(parts[1].split()).lower()
    if not needle:
        return ["ERR ARGS"]
    hits = []
    for seg in segments:
        if needle in seg.text.lower():
            hits.append(seg)
    return ["OK FIND %d" % len(hits)] + seg_lines(hits)


def range_scan(st, vid, low, high):
    """Return segments fully inside [low, high]; used by batch-style queries."""
    segments = ordered(st, vid)
    if segments is None:
        return []
    hits = []
    for seg in segments:
        if seg.start >= low and seg.end <= high:
            hits.append(seg)
    return hits
