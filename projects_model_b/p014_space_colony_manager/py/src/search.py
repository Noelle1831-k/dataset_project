"""Predicate filtering, deterministic multi-key sorting and output rows."""
from domain import BUILD_SPECS, GameError, structure_output
from lexer import decode_int


def filter_structures(items, planet, args):
    """Return canonical STRUCT lines after applying optional filters."""
    allowed = ("kind", "min_level", "max_level", "sort", "desc", "top")
    for key in args:
        if key not in allowed:
            raise GameError("ARG", "key=" + key)
    kind = args.get("kind", "").lower()
    if kind and kind not in BUILD_SPECS:
        raise GameError("ARG", "key=kind")
    min_level = 1
    max_level = 5
    if "min_level" in args:
        min_level = decode_int(args["min_level"], 1, 5)
        if min_level is None:
            raise GameError("BOUNDS", "key=min_level")
    if "max_level" in args:
        max_level = decode_int(args["max_level"], 1, 5)
        if max_level is None:
            raise GameError("BOUNDS", "key=max_level")
    if min_level > max_level:
        raise GameError("BOUNDS", "key=level_range")
    sort_name = args.get("sort", "id").lower()
    if sort_name not in ("id", "level", "kind"):
        raise GameError("ARG", "key=sort")
    desc = 0
    if "desc" in args:
        desc = decode_int(args["desc"], 0, 1)
        if desc is None:
            raise GameError("BOUNDS", "key=desc")
    top = None
    if "top" in args:
        top = decode_int(args["top"], 0, 100)
        if top is None:
            raise GameError("BOUNDS", "key=top")

    chosen = []
    for item in items:
        if kind and item.kind != kind:
            continue
        if item.level < min_level or item.level > max_level:
            continue
        chosen.append(item)

    def sort_key(item):
        if sort_name == "level":
            return (item.level, item.id)
        if sort_name == "kind":
            return (item.kind, item.id)
        return (item.id,)

    chosen.sort(key=sort_key, reverse=bool(desc))
    if top is not None:
        chosen = chosen[:top]
    lines = ["OK FILTER count=%d" % len(chosen)]
    for item in chosen:
        lines.append("STRUCT id=%s kind=%s level=%d output=%d" %
                     (item.label(), item.kind, item.level,
                      structure_output(item.kind, item.level, planet)))
    return lines
