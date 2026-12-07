"""Predicate filtering, multi-key ranking and top-K leaderboards."""

import domain as dom
import lexer
import metrics


def build_filters(pairs):
    """Translate optional leaderboard filters, raising ValueError(code)."""
    filters = {}
    if "genre" in pairs:
        genre = pairs["genre"].lower()
        if not dom.is_valid_genre(genre):
            raise ValueError("BAD_GENRE")
        filters["genre"] = genre
    if "status" in pairs:
        status = pairs["status"].upper()
        if not dom.is_valid_status(status):
            raise ValueError("BAD_STATUS")
        filters["status"] = status
    if "min_bpm" in pairs:
        try:
            floor = lexer.parse_int(pairs["min_bpm"])
        except ValueError:
            raise ValueError("BAD_BPM")
        filters["min_bpm"] = floor
    return filters


def matches(song, filters):
    """Conjunctive range/predicate scan over one song."""
    if "genre" in filters and song.genre != filters["genre"]:
        return False
    if "status" in filters and song.status != filters["status"]:
        return False
    if "min_bpm" in filters and song.bpm < filters["min_bpm"]:
        return False
    return True


def select(registry, filters):
    return [song for song in registry.songs.values() if matches(song, filters)]


def rank(songs, metric, top):
    """Sort by value DESC then id ASC, returning the first `top` entries."""
    scored = [(metrics.metric_value(song, metric), song.sid) for song in songs]
    scored.sort(key=lambda entry: (-entry[0], entry[1]))
    return scored[:top]


def leaderboard(registry, pairs):
    """Validate arguments and produce the full leaderboard output block."""
    for key in ("metric", "top"):
        if key not in pairs:
            return ["ERR MISSING_ARG"]
    metric = pairs["metric"].lower()
    if metric not in metrics.METRICS:
        return ["ERR BAD_METRIC"]
    try:
        top = lexer.parse_int(pairs["top"])
    except ValueError:
        return ["ERR BAD_ARG"]
    if top < 1 or top > 50:
        return ["ERR BAD_ARG"]
    try:
        filters = build_filters(pairs)
    except ValueError as exc:
        return ["ERR " + str(exc)]
    ranked = rank(select(registry, filters), metric, top)
    return metrics.render_leaderboard(metric, ranked)
