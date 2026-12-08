"""Predicate scans, deterministic ordering and top-K leaderboards."""
from domain import STATUSES, is_status
from lexer import LexError, ensure_keys, parse_int
from metrics import (filter_header, filter_row, leaderboard_header,
                     leaderboard_row)

FILTER_KEYS = {"status", "min_speed", "max_speed", "min_occ", "max_occ", "limit"}
LEADERBOARD_KEYS = {"top"}


def ordered_segments(segments):
    """Sort by descending score, then ascending identifier."""
    return sorted(segments, key=lambda item: (-item.score, item.id))


def filter_segments(registry, params):
    ensure_keys(params, FILTER_KEYS)
    status = params.get("status")
    if status is not None:
        status = status.upper()
        if not is_status(status):
            raise LexError("ARG")
    min_speed = parse_int(params, "min_speed", low=0, high=200)
    max_speed = parse_int(params, "max_speed", low=0, high=200)
    min_occ = parse_int(params, "min_occ", low=0, high=10000)
    max_occ = parse_int(params, "max_occ", low=0, high=10000)
    if min_speed is not None and max_speed is not None and min_speed > max_speed:
        raise LexError("ARG")
    if min_occ is not None and max_occ is not None and min_occ > max_occ:
        raise LexError("ARG")
    limit = parse_int(params, "limit", default=20, low=1, high=20)
    matches = []
    for segment in registry.all_segments():
        if status is not None and segment.status != status:
            continue
        if min_speed is not None and segment.speed < min_speed:
            continue
        if max_speed is not None and segment.speed > max_speed:
            continue
        if min_occ is not None and segment.occ < min_occ:
            continue
        if max_occ is not None and segment.occ > max_occ:
            continue
        matches.append(segment)
    emitted = ordered_segments(matches)[:limit]
    lines = [filter_header(len(matches))]
    lines.extend(filter_row(segment) for segment in emitted)
    return {"ok": True, "lines": lines}


def leaderboard(registry, params):
    ensure_keys(params, LEADERBOARD_KEYS)
    top = parse_int(params, "top", default=5, low=1, high=20)
    all_segments = registry.all_segments()
    selected = ordered_segments(all_segments)[:top]
    lines = [leaderboard_header(len(all_segments))]
    for index, segment in enumerate(selected, start=1):
        lines.append(leaderboard_row(index, segment))
    return {"ok": True, "lines": lines}
