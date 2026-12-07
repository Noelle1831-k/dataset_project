"""Predicate filtering, range scans and multi-key leaderboard ranking."""
from domain import DESCRIPTORS, KEYS, compute_profile
from lexer import read_int, read_token, reject_unknown, to_pairs

FILTER_KEYS = {"descriptor", "minScore", "maxScore", "key"}
LEADERBOARD_KEYS = {"top", "metric"}
METRICS = {"score", "energy", "calm"}


def filter_tracks(registry, tokens):
    """Scan live tracks with optional descriptor/score/key predicates."""
    pairs = to_pairs(tokens)
    if pairs is None or not reject_unknown(pairs, FILTER_KEYS):
        return ["ERR SYNTAX"]
    descriptor = read_token(pairs, "descriptor", set(DESCRIPTORS), False)
    key = read_token(pairs, "key", set(KEYS), False)
    min_score = read_int(pairs, "minScore", 0, 10000, False)
    max_score = read_int(pairs, "maxScore", 0, 10000, False)
    for field in (descriptor, key, min_score, max_score):
        if not field[0]:
            return ["ERR ARG"]
    want_descriptor = descriptor[1] if "descriptor" in pairs else None
    want_key = key[1] if "key" in pairs else None
    low = min_score[1] if "minScore" in pairs else 0
    high = max_score[1] if "maxScore" in pairs else 10000
    matches = []
    for track in registry.sorted_tracks():
        profile = compute_profile(track)
        if want_key is not None and track.key != want_key:
            continue
        if want_descriptor is not None and profile["descriptor"] != want_descriptor:
            continue
        if profile["score"] < low or profile["score"] > high:
            continue
        matches.append((track, profile))
    lines = ["OK FILTER count=%d" % len(matches)]
    for track, profile in matches:
        lines.append("MATCH %s %s score=%d" % (track.ident, profile["descriptor"], profile["score"]))
    return lines


def metric_value(profile, metric):
    """Resolve the requested ranking metric from a computed profile."""
    if metric == "energy":
        return profile["energy"]
    if metric == "calm":
        return profile["calmness"]
    return profile["score"]


def leaderboard(registry, tokens):
    """Rank tracks by metric, then score, then identifier ascending."""
    pairs = to_pairs(tokens)
    if pairs is None or not reject_unknown(pairs, LEADERBOARD_KEYS):
        return ["ERR SYNTAX"]
    top = read_int(pairs, "top", 1, 32, False)
    metric = read_token(pairs, "metric", METRICS, False)
    for field in (top, metric):
        if not field[0]:
            return ["ERR ARG"]
    limit = top[1] if "top" in pairs else 3
    chosen = metric[1] if "metric" in pairs else "score"
    rows = []
    for track in registry.sorted_tracks():
        profile = compute_profile(track)
        rows.append((track, profile, metric_value(profile, chosen)))
    rows.sort(key=lambda row: (-row[2], -row[1]["score"], row[0].ident))
    lines = []
    for position, row in enumerate(rows[:limit], start=1):
        if chosen == "score":
            lines.append("RANK %d %s score=%d" % (position, row[0].ident, row[2]))
        else:
            lines.append("RANK %d %s %s=%d score=%d" % (position, row[0].ident, chosen, row[2], row[1]["score"]))
    lines.append("OK LEADERBOARD returned=%d total=%d" % (min(limit, len(rows)), len(rows)))
    return lines
