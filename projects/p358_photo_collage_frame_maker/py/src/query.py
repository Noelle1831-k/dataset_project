"""Deterministic placement listing with geometric ordering."""

import parser
import store


def sort_key(place):
    return (place.y, place.x, place.pid)


def format_place(state, place):
    border = store.border_of(state, place.fid)
    return "P %d %d %d %d %d %d %d %d %d" % (
        place.pid,
        place.iid,
        place.fid,
        place.x,
        place.y,
        place.w,
        place.h,
        store.area_of(place),
        store.matte_of(place, border),
    )


def cmd_list(state, args):
    if len(args) != 0:
        return "ERR E_ARGS"
    if not state.has_canvas():
        return "ERR E_NO_CANVAS"
    ordered = sorted(state.places.values(), key=sort_key)
    lines = ["LIST %d" % len(ordered)]
    index = 0
    while index < len(ordered):
        lines.append(format_place(state, ordered[index]))
        index += 1
    return "\n".join(lines)
