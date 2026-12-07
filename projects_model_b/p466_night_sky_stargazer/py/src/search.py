"""Predicate filtering and deterministic brightness rankings."""
from domain import DEC_MAX, DEC_MIN, MAG_MAX, MAG_MIN, RA_MAX, RA_MIN, valid_kind
from lexer import ParseError, parse_int, parse_name, split_pair

BOUNDS = {
    "mag_min": (MAG_MIN, MAG_MAX),
    "mag_max": (MAG_MIN, MAG_MAX),
    "ra_min": (RA_MIN, RA_MAX),
    "ra_max": (RA_MIN, RA_MAX),
    "dec_min": (DEC_MIN, DEC_MAX),
    "dec_max": (DEC_MIN, DEC_MAX),
}


def parse_filter(tokens):
    """Decode optional key=value filter predicates."""
    spec = {}
    for token in tokens:
        key, raw = split_pair(token)
        if key == "kind":
            spec[key] = valid_kind(raw)
        elif key == "constellation":
            spec[key] = parse_name(raw, allow_dash=True, max_len=20)
        elif key in BOUNDS:
            low, high = BOUNDS[key]
            spec[key] = parse_int(raw, low, high)
        else:
            raise ParseError("BAD_FIELD")
    return spec


def matches(obj, spec):
    """Evaluate all enabled predicates with inclusive bounds."""
    if "kind" in spec and obj.kind != spec["kind"]:
        return False
    if "constellation" in spec and obj.constellation != spec["constellation"]:
        return False
    if "mag_min" in spec and obj.magnitude < spec["mag_min"]:
        return False
    if "mag_max" in spec and obj.magnitude > spec["mag_max"]:
        return False
    if "ra_min" in spec and obj.ra < spec["ra_min"]:
        return False
    if "ra_max" in spec and obj.ra > spec["ra_max"]:
        return False
    if "dec_min" in spec and obj.dec < spec["dec_min"]:
        return False
    if "dec_max" in spec and obj.dec > spec["dec_max"]:
        return False
    return True


def rank_key(obj):
    """Brightness first, then ascending identifier."""
    return obj.magnitude, obj.id


def filter_objects(registry, spec):
    """Select and sort records matching a filter specification."""
    return sorted((obj for obj in registry.items() if matches(obj, spec)), key=rank_key)


def leaderboard(registry, limit):
    """Return at most limit records in canonical bright-first order."""
    return sorted(registry.items(), key=rank_key)[:limit]
