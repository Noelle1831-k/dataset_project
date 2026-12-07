"""Create/update/align state transitions with invariant checks."""

import ranking
from parser import parse_bounded, valid_id
from store import Frame

COORD_LIMIT = 1000000
LUM_LIMIT = 10000


def parse_frame_args(tokens):
    if len(tokens) != 7:
        return None, "SYNTAX"
    fid = tokens[1]
    if not valid_id(fid):
        return None, "ARG"
    x = parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT)
    y = parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT)
    w = parse_bounded(tokens[4], 1, 100000)
    h = parse_bounded(tokens[5], 1, 100000)
    lum = parse_bounded(tokens[6], 0, LUM_LIMIT)
    if x is None or y is None or w is None or h is None or lum is None:
        return None, "ARG"
    return Frame(fid, x, y, w, h, lum), None


def apply_add(store, history, tokens):
    frame, error = parse_frame_args(tokens)
    if error is not None:
        return error
    if store.find(frame.fid) is not None:
        return "DUP_ID"
    if store.is_full():
        return "FULL"
    history.begin()
    store.insert(frame)
    history.record_add(frame.fid)
    return None


def apply_move(store, history, tokens):
    if len(tokens) != 4:
        return "SYNTAX"
    if not valid_id(tokens[1]):
        return "ARG"
    dx = parse_bounded(tokens[2], -COORD_LIMIT, COORD_LIMIT)
    dy = parse_bounded(tokens[3], -COORD_LIMIT, COORD_LIMIT)
    if dx is None or dy is None:
        return "ARG"
    frame = store.find(tokens[1])
    if frame is None:
        return "NO_ID"
    next_x = frame.x + dx
    next_y = frame.y + dy
    if next_x < -COORD_LIMIT or next_x > COORD_LIMIT:
        return "RANGE"
    if next_y < -COORD_LIMIT or next_y > COORD_LIMIT:
        return "RANGE"
    history.begin()
    history.record_move(frame.fid, frame.x, frame.y)
    frame.x = next_x
    frame.y = next_y
    return None


def apply_expose(store, history, tokens):
    if len(tokens) != 3:
        return "SYNTAX"
    if not valid_id(tokens[1]):
        return "ARG"
    delta = parse_bounded(tokens[2], -LUM_LIMIT, LUM_LIMIT)
    if delta is None:
        return "ARG"
    frame = store.find(tokens[1])
    if frame is None:
        return "NO_ID"
    next_lum = frame.lum + delta
    if next_lum < 0:
        next_lum = 0
    elif next_lum > LUM_LIMIT:
        next_lum = LUM_LIMIT
    if next_lum != frame.lum:
        history.begin()
        history.record_lum(frame.fid, frame.lum)
        frame.lum = next_lum
    return None


def align_frames(store, history, tolerance):
    ordered = ranking.order_for_align(store)
    if not ordered:
        return 0, 0, 0, 0
    plan = []
    seams = 0
    cursor = ordered[0].x + ordered[0].w
    index = 1
    while index < len(ordered):
        frame = ordered[index]
        gap = frame.x - cursor
        target = frame.x
        if gap < 0:
            target = cursor
            plan.append((frame, target))
        elif gap > tolerance:
            seams += 1
        cursor = target + frame.w
        index += 1
    total_shift = 0
    if plan:
        history.begin()
        for frame, target in plan:
            total_shift += target - frame.x
            history.record_move(frame.fid, frame.x, frame.y)
            frame.x = target
    return len(plan), total_shift, seams, store.span_width()
