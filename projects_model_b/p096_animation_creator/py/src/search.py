"""Predicate filtering, deterministic sorting and top-K ranking."""

from lexer import (EASINGS, ORDERS, SORTS, decode_enum, decode_int,
                   decode_name, require_keys)

FILTER_KEYS = {"track", "easing", "frame_min", "frame_max", "value_min",
               "value_max", "sort", "order", "limit"}


def filter_lines(repository, args):
    """Apply inclusive range predicates and return the requested page."""
    require_keys(args, FILTER_KEYS, set())
    wanted = decode_name(args["track"]) if "track" in args else None
    easing = decode_enum(args["easing"], EASINGS) if "easing" in args else None
    fmin = decode_int(args.get("frame_min", "0"), 0, 10000)
    fmax = decode_int(args.get("frame_max", "10000"), 0, 10000)
    vmin = decode_int(args.get("value_min", "0"), 0, 10000)
    vmax = decode_int(args.get("value_max", "10000"), 0, 10000)
    if fmin > fmax or vmin > vmax:
        from lexer import LexError
        raise LexError("RANGE")
    sort = decode_enum(args.get("sort", "frame"), SORTS)
    order = decode_enum(args.get("order", "asc"), ORDERS)
    limit = decode_int(args.get("limit", "1000"), 1, 10000)
    rows = []
    for track in repository.ordered():
        if wanted is not None and track.name != wanted:
            continue
        for key in track.keys:
            if easing is not None and key.easing != easing:
                continue
            if key.frame < fmin or key.frame > fmax:
                continue
            if key.value < vmin or key.value > vmax:
                continue
            rows.append((track.name, key))
    if sort == "frame":
        rows.sort(key=lambda row: (row[1].frame, row[0]), reverse=order == "desc")
    elif sort == "value":
        rows.sort(key=lambda row: (row[1].value, row[0], row[1].frame),
                  reverse=order == "desc")
    else:
        rows.sort(key=lambda row: (row[0], row[1].frame), reverse=order == "desc")
    rows = rows[:limit]
    lines = ["FILTER count=%d" % len(rows)]
    for name, key in rows:
        lines.append("TRACK %s FRAME %d VALUE %d EASING %s" %
                     (name, key.frame, key.value, key.easing))
    return lines
