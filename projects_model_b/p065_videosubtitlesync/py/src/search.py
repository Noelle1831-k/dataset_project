"""Predicate filtering, deterministic ordering, and top-K leaderboards."""
from domain import MAX_CONFIDENCE, MAX_OFFSET, MIN_CONFIDENCE, MIN_OFFSET
from metrics import format_track
from lexer import decode_id, decode_int, decode_lang

FILTER_KEYS = {"id", "lang", "min_conf", "max_conf", "min_offset", "max_offset"}
RANK_KEYS = {"metric", "limit", "lang"}
METRICS = {"score", "confidence", "offset"}


def _unknown(pairs, allowed):
    for key, _ in pairs:
        if key not in allowed:
            return "UNKNOWN_KEY"
    return None


def filter_tracks(registry, pairs):
    """Apply inclusive AND filters and sort matches by identifier."""
    error = _unknown(pairs, FILTER_KEYS)
    if error is not None:
        return None, error
    if not pairs:
        return None, "MISSING_ARG"
    args = dict(pairs)
    filters = {}
    if "id" in args:
        filters["id"], error = decode_id(args["id"])
        if error is not None:
            return None, error
    if "lang" in args:
        filters["lang"], error = decode_lang(args["lang"])
        if error is not None:
            return None, error
    for key, low, high in (
        ("min_conf", MIN_CONFIDENCE, MAX_CONFIDENCE),
        ("max_conf", MIN_CONFIDENCE, MAX_CONFIDENCE),
        ("min_offset", MIN_OFFSET, MAX_OFFSET),
        ("max_offset", MIN_OFFSET, MAX_OFFSET),
    ):
        if key in args:
            filters[key], error = decode_int(args[key], low, high)
            if error is not None:
                return None, error
    if filters.get("min_conf", 0) > filters.get("max_conf", MAX_CONFIDENCE):
        return None, "RANGE"
    if filters.get("min_offset", MIN_OFFSET) > filters.get("max_offset", MAX_OFFSET):
        return None, "RANGE"
    matched = []
    for track in registry.tracks():
        if "id" in filters and track.track_id != filters["id"]:
            continue
        if "lang" in filters and track.lang != filters["lang"]:
            continue
        if "min_conf" in filters and track.confidence < filters["min_conf"]:
            continue
        if "max_conf" in filters and track.confidence > filters["max_conf"]:
            continue
        if "min_offset" in filters and track.offset < filters["min_offset"]:
            continue
        if "max_offset" in filters and track.offset > filters["max_offset"]:
            continue
        matched.append(track)
    lines = [f"OK FILTER matches={len(matched)}"]
    lines.extend(format_track(track) for track in matched)
    return lines, None


def leaderboard(registry, pairs):
    """Return a metric-ordered top-K table with identifier tie-breaks."""
    error = _unknown(pairs, RANK_KEYS)
    if error is not None:
        return None, error
    if len(pairs) < 2:
        return None, "MISSING_ARG"
    if len(pairs) > 3:
        return None, "EXTRA_ARG"
    args = dict(pairs)
    if "metric" not in args or "limit" not in args:
        return None, "MISSING_ARG"
    metric = args["metric"]
    if metric not in METRICS:
        return None, "TYPE"
    limit, error = decode_int(args["limit"], 1, 50)
    if error is not None:
        return None, error
    lang = None
    if "lang" in args:
        lang, error = decode_lang(args["lang"])
        if error is not None:
            return None, error
    candidates = [
        track for track in registry.tracks()
        if lang is None or track.lang == lang
    ]
    if metric == "offset":
        candidates.sort(key=lambda track: (abs(track.offset), track.track_id))
        value_for = lambda track: abs(track.offset)
    else:
        candidates.sort(key=lambda track: (
            -getattr(track, metric) if metric == "confidence" else -track.score(),
            track.track_id,
        ))
        value_for = lambda track: track.score() if metric == "score" else track.confidence
    shown = candidates[:limit]
    lines = [f"OK LEADERBOARD metric={metric} count={len(shown)}"]
    for position, track in enumerate(shown, 1):
        lines.append(
            f"{position} id={track.track_id} value={value_for(track)} score={track.score()}"
        )
    return lines, None
