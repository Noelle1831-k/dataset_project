"""Predicate filtering, canonical multi-key ordering, and top-K ranks."""

from functools import cmp_to_key
from lexer import LexError, require_keys, optional_int
from domain import KINDS, VERDICTS, risk_band, is_alert, normalize_enum


def _decode_enum(raw, allowed, code):
    try:
        return normalize_enum(raw, allowed, code)
    except ValueError as exc:
        raise LexError(str(exc)) from exc


def _compare(left, right, sort_key, descending):
    """Primary ordering, always resolving ties by ascending id."""
    if sort_key == "score":
        first, second = left.score, right.score
    elif sort_key == "name":
        first, second = left.name, right.name
    else:
        first, second = left.id, right.id
    if first < second:
        return 1 if descending else -1
    if first > second:
        return -1 if descending else 1
    if left.id < right.id:
        return -1
    if left.id > right.id:
        return 1
    return 0


def filter_records(registry, args):
    """Apply domain predicates and emit bounded result rows."""
    require_keys(args, {"kind", "verdict", "min", "max", "sort", "order", "limit"}, ())
    kind = None
    verdict = None
    if "kind" in args:
        kind = _decode_enum(args["kind"], KINDS, "KIND")
    if "verdict" in args:
        verdict = _decode_enum(args["verdict"], VERDICTS, "VERDICT")
    minimum = optional_int(args, "min", 0)
    maximum = optional_int(args, "max", 10000)
    if minimum < 0 or maximum > 10000 or minimum > maximum:
        raise LexError("RANGE")
    sort_key = args.get("sort", "id").lower()
    if sort_key not in ("score", "id", "name"):
        raise LexError("SYNTAX")
    order = args.get("order", "asc").lower()
    if order not in ("asc", "desc"):
        raise LexError("SYNTAX")
    limit = optional_int(args, "limit", 50)
    if limit < 1 or limit > 100:
        raise LexError("RANGE")
    rows = [record for record in registry.ordered()
            if (kind is None or record.kind == kind)
            and (verdict is None or record.verdict == verdict)
            and minimum <= record.score <= maximum]
    rows.sort(key=cmp_to_key(
        lambda a, b: _compare(a, b, sort_key, order == "desc")))
    emitted = rows[:limit]
    lines = ["ROWS %d" % len(emitted)]
    for record in emitted:
        lines.append(
            "ROW id=%s name=%s kind=%s score=%d verdict=%s band=%s alert=%d"
            % (record.id, record.name, record.kind, record.score,
               record.verdict, risk_band(record.score), 1 if is_alert(record) else 0))
    return lines


def leaderboard(registry, args):
    """Return the highest-risk records with stable id tie-breaking."""
    require_keys(args, {"k", "kind"}, ())
    top = optional_int(args, "k", 5)
    if top < 1 or top > 20:
        raise LexError("RANGE")
    kind = None
    if "kind" in args:
        kind = _decode_enum(args["kind"], KINDS, "KIND")
    rows = [record for record in registry.ordered()
            if kind is None or record.kind == kind]
    rows.sort(key=cmp_to_key(lambda a, b: _compare(a, b, "score", True)))
    rows = rows[:top]
    lines = ["RANK %d" % len(rows)]
    for position, record in enumerate(rows, 1):
        lines.append("RANK %d id=%s name=%s score=%d verdict=%s band=%s"
                     % (position, record.id, record.name, record.score,
                        record.verdict, risk_band(record.score)))
    return lines
