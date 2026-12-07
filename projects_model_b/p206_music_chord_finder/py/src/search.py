"""Predicate filtering, stable ordering, and top-K selection."""
from functools import cmp_to_key

from domain import QUALITIES, ROOTS, render_event, validate_token
from lexer import parse_int

FILTER_KEYS = {
    "chord", "quality", "min_beats", "max_beats", "min_velocity",
    "max_velocity", "sort", "dir", "limit",
}
SORT_KEYS = {"id", "chord", "beats", "velocity"}


def _primary(event, key):
    """Extract the selected primary sort value."""
    return getattr(event, key)


def _compare(left, right, key, direction):
    """Compare by primary key, then always by ascending ID."""
    left_value = _primary(left, key)
    right_value = _primary(right, key)
    if left_value != right_value:
        order = -1 if left_value < right_value else 1
        return order if direction == "asc" else -order
    if left.id == right.id:
        return 0
    return -1 if left.id < right.id else 1


def _decode_range(args, low_key, high_key):
    """Decode an optional inclusive integer range."""
    low = 0
    high = 9999
    if low_key in args:
        low = parse_int(args[low_key], 0, 9999)
        if low is None:
            return None
    if high_key in args:
        high = parse_int(args[high_key], 0, 9999)
        if high is None:
            return None
    return (low, high) if low <= high else None


def select_events(events, args):
    """Apply predicates and deterministic top-K ordering."""
    if any(key not in FILTER_KEYS for key in args):
        return None, "ERR ARG"
    sort_key = args.get("sort", "id")
    direction = args.get("dir", "asc")
    if sort_key not in SORT_KEYS or direction not in ("asc", "desc"):
        return None, "ERR ARG"
    limit = parse_int(args.get("limit", "20"), 1, 50)
    if limit is None:
        return None, "ERR ARG"
    for key in ("chord", "quality"):
        if key in args and validate_token(key, args[key]) is None:
            return None, "ERR ARG"
    beat_range = _decode_range(args, "min_beats", "max_beats")
    velocity_range = _decode_range(args, "min_velocity", "max_velocity")
    if beat_range is None or velocity_range is None:
        return None, "ERR ARG"
    rows = [
        event for event in events
        if (args.get("chord") is None or event.chord == args["chord"])
        and (args.get("quality") is None or event.quality == args["quality"])
        and beat_range[0] <= event.beats <= beat_range[1]
        and velocity_range[0] <= event.velocity <= velocity_range[1]
    ]
    rows.sort(key=cmp_to_key(
        lambda left, right: _compare(left, right, sort_key, direction)))
    return (len(rows), rows[:limit]), None


def filter_events(events, args):
    """Render filtered events with matched/shown counters."""
    selected, error = select_events(events, args)
    if error is not None:
        return [error]
    matched, rows = selected
    lines = [f"FILTER matched={matched} shown={len(rows)}"]
    lines.extend(render_event(event) for event in rows)
    return lines
