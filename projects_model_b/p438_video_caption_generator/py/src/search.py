"""Predicate filtering, multi-key ranking and top-K selection."""
from lexer import only, parse_int, valid_tag

METRICS = ("cues", "coverage", "chars")


def metric_value(video, metric):
    """Return the integer metric used by the leaderboard."""
    if metric == "cues":
        return len(video.cues)
    if metric == "coverage":
        return video.coverage_bp()
    return video.chars()


def filter_videos(registry, lang=None, min_ms=None, max_ms=None):
    """Scan the repository for videos matching every supplied predicate."""
    selected = []
    for video in registry.videos():
        if lang is not None and video.lang != lang:
            continue
        if min_ms is not None and video.dur_ms < min_ms:
            continue
        if max_ms is not None and video.dur_ms > max_ms:
            continue
        selected.append(video)
    return selected


def rank_videos(videos, metric, limit):
    """Sort metric descending, identifier ascending, then take top K."""
    ordered = sorted(videos, key=lambda video: (-metric_value(video, metric), video.vid))
    return ordered[:limit]


def decode_leaderboard(pairs, registry):
    """Validate optional filters and return selected top videos."""
    problem = only(pairs, {"metric", "limit", "lang", "min_ms", "max_ms"})
    if problem:
        return None, None, problem
    if "metric" not in pairs or "limit" not in pairs:
        return None, None, "ARG"
    metric = pairs["metric"]
    if metric not in METRICS:
        return None, None, "ARG"
    limit, problem = parse_int(pairs["limit"], 1, 100)
    if problem:
        return None, None, problem
    lang = pairs.get("lang")
    if lang is not None and not valid_tag(lang, 12):
        return None, None, "ARG"
    low, high = 0, 3600000
    if "min_ms" in pairs:
        low, problem = parse_int(pairs["min_ms"], 0, 3600000)
        if problem:
            return None, None, problem
    if "max_ms" in pairs:
        high, problem = parse_int(pairs["max_ms"], 0, 3600000)
        if problem:
            return None, None, problem
    if low > high:
        return None, None, "RANGE"
    if "min_ms" not in pairs:
        low = None
    if "max_ms" not in pairs:
        high = None
    selected = filter_videos(registry, lang, low, high)
    return rank_videos(selected, metric, limit), metric, None
