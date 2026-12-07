"""Filtering, range scanning and listing of frames."""
import parser as P
import ranking as R


def select_frames(st, style_filter, min_border):
    picked = []
    for frame in st.frames:
        if style_filter != "*" and frame.style != style_filter:
            continue
        if frame.border < min_border:
            continue
        picked.append(frame)
    return picked


def cmd_list(st, tokens):
    if not st.has_canvas:
        return (["ERR NO_CANVAS"], False)
    if not P.arity(tokens, 4):
        return (["ERR ARG"], False)
    key = tokens[1]
    if not P.in_set(key, P.SORTS):
        return (["ERR SORT"], False)
    style_filter = tokens[2]
    if style_filter != "*" and not P.in_set(style_filter, P.STYLES):
        return (["ERR STYLE"], False)
    min_border, ok = P.parse_uint(tokens[3])
    if not ok:
        return (["ERR ARG"], False)
    picked = select_frames(st, style_filter, min_border)
    ordered = R.sort_frames(picked, key)
    lines = ["OK LIST %d" % len(ordered)]
    for frame in ordered:
        lines.append(frame.render())
    return (lines, True)


def find_by_style(st, style):
    hits = []
    for frame in st.frames:
        if frame.style == style:
            hits.append(frame.id)
    return hits


def border_range(st, low, high):
    """Return frames whose border lies in the inclusive window."""
    hits = []
    for frame in st.frames:
        if frame.border >= low and frame.border <= high:
            hits.append(frame)
    return hits


def overlapping(st, x, y, w, h):
    """Inclusive rectangle intersection scan."""
    hits = []
    for frame in st.frames:
        if frame.x + frame.w < x:
            continue
        if frame.x > x + w:
            continue
        if frame.y + frame.h < y:
            continue
        if frame.y > y + h:
            continue
        hits.append(frame.id)
    return hits
