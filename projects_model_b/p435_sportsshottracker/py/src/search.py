"""Predicate filtering, range scans and deterministic leaderboard ranking."""

from lexer import LexError, check_keys, decode_choice, decode_int, optional
from domain import OUTCOMES, SHOT_TYPES

FILTER_KEYS = ("type", "outcome", "min_dist", "max_dist")
METRICS = ("acc", "made", "volume")
DEFAULT_TOP = 3


def parse_filters(args):
    """Decode optional report predicates from already-known argument keys."""
    check_keys(args, FILTER_KEYS)
    filters = {"type": None, "outcome": None, "min_dist": 0, "max_dist": 9999}
    if optional(args, "type") is not None:
        filters["type"] = decode_choice(args["type"], SHOT_TYPES)
    if optional(args, "outcome") is not None:
        filters["outcome"] = decode_choice(args["outcome"], OUTCOMES)
    low = optional(args, "min_dist")
    high = optional(args, "max_dist")
    if low is not None:
        filters["min_dist"] = decode_int(low, 0, 9999)
    if high is not None:
        filters["max_dist"] = decode_int(high, 0, 9999)
    if filters["min_dist"] > filters["max_dist"]:
        raise LexError("RANGE")
    return filters


def matches(shot, filters):
    """Evaluate every active predicate against one shot."""
    if filters["type"] is not None and shot.shot_type != filters["type"]:
        return False
    if filters["outcome"] is not None and shot.outcome != filters["outcome"]:
        return False
    if shot.dist < filters["min_dist"] or shot.dist > filters["max_dist"]:
        return False
    return True


def select(shots, filters):
    """Return the filtered shot list in logging order."""
    return [shot for shot in shots if matches(shot, filters)]


def sort_by_distance(shots):
    """Stable distance scan with shot-id as the secondary key."""
    return sorted(shots, key=lambda shot: (shot.dist, shot.shot_id))


def rank_athletes(entries, metric):
    """Order leaderboard entries by metric with id-based tie-breaking."""
    if metric == "acc":
        key = lambda e: (-e["acc_bps"], -e["made"], e["athlete_id"])
    elif metric == "made":
        key = lambda e: (-e["made"], e["athlete_id"])
    else:
        key = lambda e: (-e["attempts"], e["athlete_id"])
    ordered = sorted(entries, key=key)
    for position, entry in enumerate(ordered, start=1):
        entry["rank"] = position
    return ordered
