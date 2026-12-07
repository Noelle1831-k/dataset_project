"""Predicate filtering, range scanning and multi-key ranking."""

from domain import score_of
from lexer import decode_bounded, decode_int, decode_word
from metrics import format_match

RANGE_KEYS = ("brightness", "contrast", "saturation", "score", "applies")


def metric_value(preset, key):
    """Resolve a filterable key to its integer value."""
    if key == "score":
        return score_of(preset)
    return preset[key]


def select(registry, fields):
    """Filter presets by an inclusive integer window plus optional effect."""
    key = fields.get("key")
    raw_min = fields.get("min")
    raw_max = fields.get("max")
    if key is None or raw_min is None or raw_max is None:
        return [], "MISSING_ARG"
    if key not in RANGE_KEYS:
        return [], "BAD_KEY"
    low, err = decode_int(raw_min)
    if err is not None:
        return [], err
    high, err = decode_int(raw_max)
    if err is not None:
        return [], err
    if low > high:
        return [], "RANGE"
    effect = None
    if "effect" in fields:
        effect, err = decode_word(fields["effect"], ("NONE", "BLUR", "SHARPEN"))
        if err is not None:
            return [], err
    for extra in fields:
        if extra not in ("key", "min", "max", "effect"):
            return [], "BAD_KEY"
    matches = []
    for preset in registry.sorted_presets():
        value = metric_value(preset, key)
        if value < low or value > high:
            continue
        if effect is not None and preset["effect"] != effect:
            continue
        matches.append(preset)
    lines = ["FILTER count=%d" % len(matches)]
    for preset in matches:
        lines.append(format_match(preset))
    return lines, None


def rank(registry, fields):
    """Top-N leaderboard ordered by score desc then id asc."""
    raw_n = fields.get("n")
    if raw_n is None:
        return [], "MISSING_ARG"
    limit, err = decode_bounded(raw_n, 1, 100000)
    if err is not None:
        return [], err
    for extra in fields:
        if extra != "n":
            return [], "BAD_KEY"
    if registry.is_empty():
        return [], "EMPTY"
    ordered = sorted(registry.sorted_presets(), key=lambda p: (-score_of(p), p["id"]))
    picked = ordered[:limit]
    lines = ["RANK count=%d" % len(picked)]
    for index, preset in enumerate(picked):
        lines.append("RANK %d id=%s score=%d" % (index + 1, preset["id"], score_of(preset)))
    return lines, None
