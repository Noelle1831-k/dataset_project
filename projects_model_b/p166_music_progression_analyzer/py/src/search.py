"""Predicate filtering, stable multi-key sorting and top-K selection."""
from lexer import EngineError, parse_int, reject_unknown

from domain import QUALITIES, note_name
from metrics import render_track

FILTER_KEYS = {
    "id", "key", "mode", "quality", "min_len", "max_len",
    "sort", "order", "top",
}
SORT_KEYS = {"id", "length", "tension", "complexity", "density"}


def apply_filter(registry, args):
    """Select tracks by conjunctive predicates and render the result."""
    reject_unknown(args, FILTER_KEYS)
    if "key" in args:
        note_name(args["key"])
    if "mode" in args and args["mode"] not in ("major", "minor"):
        raise EngineError("BAD_ARG")
    if "quality" in args and args["quality"] not in QUALITIES:
        raise EngineError("BAD_ARG")
    low = parse_int(args.get("min_len", "1"), 1, 16)
    high = parse_int(args.get("max_len", "16"), 1, 16)
    if low > high:
        raise EngineError("BAD_ARG")
    sort_key = args.get("sort", "id")
    if sort_key not in SORT_KEYS:
        raise EngineError("BAD_ARG")
    order = args.get("order", "asc")
    if order not in ("asc", "desc"):
        raise EngineError("BAD_ARG")
    top = parse_int(args["top"], 0, 64) if "top" in args else None
    selected = []
    for track in registry.values():
        if "id" in args and track.ident != args["id"]:
            continue
        if "key" in args and track.key != note_name(args["key"])[0]:
            continue
        if "mode" in args and track.mode != args["mode"]:
            continue
        if "quality" in args and not progression_has(track, args["quality"]):
            continue
        if track.length < low or track.length > high:
            continue
        selected.append(track)
    selected.sort(key=lambda item: item.ident)
    if sort_key == "id":
        if order == "desc":
            selected.sort(key=lambda item: item.ident, reverse=True)
    else:
        selected.sort(key=lambda item: track_field(item, sort_key),
                      reverse=(order == "desc"))
    if top is not None:
        selected = selected[:top]
    lines = [render_track(track) for track in selected]
    lines.append("RESULT count=%d" % len(selected))
    return lines


def progression_has(track, quality):
    """Whether any chord in a track carries the requested quality."""
    return any(chord.quality == quality for chord in track.chords)


def track_field(track, name):
    """Resolve a numeric or textual sort field."""
    if name == "length":
        return track.length
    if name == "tension":
        return track.tension
    if name == "complexity":
        return track.complexity
    return track.density
