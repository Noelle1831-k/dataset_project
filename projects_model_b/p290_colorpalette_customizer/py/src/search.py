"""Inclusive predicate filters, multi-key sorting, and top-K ranking."""

from domain import metric_value, validate_metric
from lexer import LexError, parse_range, validate_args
from metrics import render_ids

FILTER_KEYS = {
    "min_sat", "max_sat", "min_light", "max_light",
    "min_contrast", "max_contrast", "min_hue", "max_hue",
}
RANK_KEYS = {"metric", "limit"}


def _bounds(raw, prefix, upper_key, low, high):
    """Decode optional lower and upper bounds and check interval order."""
    lower = parse_range(raw[prefix], low, high) if prefix in raw else low
    upper = parse_range(raw[upper_key], low, high) if upper_key in raw else high
    if lower > upper:
        raise LexError("RANGE")
    return lower, upper


def apply_filter(colors, raw):
    """Scan records with inclusive ranges and render an id-sorted result."""
    args = validate_args(raw, FILTER_KEYS)
    sat_lo, sat_hi = _bounds(args, "min_sat", "max_sat", 0, 100)
    light_lo, light_hi = _bounds(args, "min_light", "max_light", 0, 100)
    con_lo, con_hi = _bounds(args, "min_contrast", "max_contrast", 0, 100)
    hue_lo, hue_hi = _bounds(args, "min_hue", "max_hue", 0, 359)
    kept = []
    for color in colors:
        if not (sat_lo <= color.sat <= sat_hi):
            continue
        if not (light_lo <= color.light <= light_hi):
            continue
        if not (con_lo <= color.contrast <= con_hi):
            continue
        if hue_lo <= color.hue <= hue_hi:
            kept.append(color.ident)
    kept.sort()
    return f"FILTER count={len(kept)} ids={render_ids(kept)}"


def apply_leaderboard(colors, raw):
    """Rank by descending metric then ascending id for a stable tie-break."""
    args = validate_args(raw, RANK_KEYS)
    if "metric" not in args:
        raise LexError("SYNTAX")
    metric = args["metric"]
    limit = parse_range(args.get("limit", "3"), 1, 20)
    validate_metric(metric)
    ranked = sorted(colors, key=lambda color: (-metric_value(color, metric), color.ident))
    selected = [color.ident for color in ranked[:limit]]
    return f"LEADERBOARD metric={metric} top={render_ids(selected)}"
