"""Aggregate statistics and report formatting."""

import parser
import store


def accumulate(state):
    total = 0
    matte = 0
    top = 0
    low = 0
    first = True
    for place in state.places.values():
        area = store.area_of(place)
        total += area
        matte += store.matte_of(place, store.border_of(state, place.fid))
        if first:
            top = area
            low = area
            first = False
        elif area > top:
            top = area
        elif area < low:
            low = area
    return total, matte, top, low


def cmd_stats(state, args):
    if len(args) != 0:
        return "ERR E_ARGS"
    if not state.has_canvas():
        return "ERR E_NO_CANVAS"
    count = len(state.places)
    total, matte, top, low = accumulate(state)
    canvas = state.area()
    free = canvas - total
    if free < 0:
        free = 0
    mean = total // count if count > 0 else 0
    fields = (
        count,
        len(state.images),
        len(state.frames),
        canvas,
        total,
        free,
        mean,
        top,
        low,
        matte,
    )
    return "STATS " + " ".join(str(v) for v in fields)
