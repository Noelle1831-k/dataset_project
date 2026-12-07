"""Predicate filtering, stable sorting, and bounded result rendering."""
import functools
from lexer import InputError, int_arg, parse_kind, parse_status

FIELDS = ("id", "x", "y", "value", "cost", "points", "status")


def _compare(left, right, field, descending):
    """Compare two pieces by one primary field with an id tie-break."""
    a = left.field(field)
    b = right.field(field)
    if a != b:
        if descending:
            return -1 if a > b else 1
        return -1 if a < b else 1
    if left.piece_id == right.piece_id:
        return 0
    return -1 if left.piece_id < right.piece_id else 1


def parse_query(args):
    """Validate optional query arguments and return normalized options."""
    allowed = {"kind", "status", "min_value", "sort", "order", "limit"}
    for key in args:
        if key not in allowed:
            raise InputError("SYNTAX")
    kind = "ANY"
    if "kind" in args:
        kind = args["kind"].upper()
        if kind != "ANY":
            kind = parse_kind(args["kind"])
    status = parse_status(args["status"]) if "status" in args else "ANY"
    min_value = int_arg(args, "min_value", 0, 999) if "min_value" in args else 0
    field = args.get("sort", "id").lower()
    if field not in FIELDS:
        raise InputError("BOUNDS")
    order = args.get("order", "asc").lower()
    if order not in ("asc", "desc"):
        raise InputError("BOUNDS")
    limit = int_arg(args, "limit", 0, 1000) if "limit" in args else -1
    return kind, status, min_value, field, order == "desc", limit


def run_query(registry, args):
    """Filter pieces, sort deterministically, and emit the result protocol."""
    kind, status, min_value, field, descending, limit = parse_query(args)
    selected = []
    for piece in registry.pieces():
        if kind != "ANY" and piece.kind != kind:
            continue
        if status != "ANY" and piece.status != status:
            continue
        if piece.value < min_value:
            continue
        selected.append(piece)
    selected.sort(key=functools.cmp_to_key(
        lambda a, b: _compare(a, b, field, descending)))
    if limit >= 0 and len(selected) > limit:
        selected = selected[:limit]
    lines = [f"RESULT count={len(selected)}"]
    for piece in selected:
        lines.append(
            f"PIECE id={piece.piece_id} x={piece.x} y={piece.y} "
            f"value={piece.value} cost={piece.cost} kind={piece.kind} "
            f"status={piece.status} points={piece.points()}")
    return lines
