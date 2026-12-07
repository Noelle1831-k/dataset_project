"""Filter predicates, multi-key ordering and top-K selection."""

from lexer import LexError, check_keys, decode_bounded
from domain import SIZE_MAX

FILTER_KEYS = ("mode", "min", "max", "target", "sort", "dir", "topk")
SORT_FIELDS = ("id", "size", "ratio")
DIRECTIONS = ("asc", "desc")
TOPK_MAX = 100000000


def parse_filter(raw_args):
    """Validate FILTER arguments and normalise them into a criteria dict."""
    check_keys(raw_args, FILTER_KEYS)
    mode = "ALL"
    if "mode" in raw_args:
        mode = raw_args["mode"].upper()
        if mode not in ("ALL", "FULL", "INCR"):
            raise LexError("BAD_ARG")
    low = 0
    high = SIZE_MAX
    if "min" in raw_args:
        low = decode_bounded(raw_args["min"], 0, SIZE_MAX)
    if "max" in raw_args:
        high = decode_bounded(raw_args["max"], 0, SIZE_MAX)
    if low > high:
        raise LexError("RANGE")
    sort = raw_args.get("sort", "id").lower()
    if sort not in SORT_FIELDS:
        raise LexError("BAD_SORT")
    direction = raw_args.get("dir", "asc").lower()
    if direction not in DIRECTIONS:
        raise LexError("BAD_ARG")
    topk = None
    if "topk" in raw_args:
        topk = decode_bounded(raw_args["topk"], 0, TOPK_MAX)
    return {
        "mode": mode,
        "min": low,
        "max": high,
        "target": raw_args.get("target"),
        "sort": sort,
        "dir": direction,
        "topk": topk,
    }


def _matches(archive, criteria):
    """Short-circuit predicate chain for one archive."""
    if criteria["mode"] != "ALL" and archive.mode != criteria["mode"]:
        return False
    if archive.size < criteria["min"] or archive.size > criteria["max"]:
        return False
    needle = criteria["target"]
    if needle is not None and needle not in archive.target:
        return False
    return True


def _primary(archive, field):
    """Numeric or textual ordering key named by the sort field."""
    if field == "size":
        return archive.size
    if field == "ratio":
        return archive.ratio
    return archive.ident


def order_rows(items, field, direction):
    """Stable double sort: identifier first, then the requested key."""
    rows = sorted(items, key=lambda item: item.ident)
    rows = sorted(rows, key=lambda item: _primary(item, field),
                  reverse=(direction == "desc"))
    return rows


def select_rows(items, criteria):
    """Apply predicates, ordering and an optional top-K cap."""
    rows = [item for item in items if _matches(item, criteria)]
    rows = order_rows(rows, criteria["sort"], criteria["dir"])
    topk = criteria["topk"]
    if topk is not None:
        rows = rows[:topk]
    return rows
