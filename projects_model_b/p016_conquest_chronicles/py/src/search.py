"""Predicate filtering, range scans and leaderboard ranking."""

from domain import DomainError, TERRAINS
from lexer import LexError, bounded_int, split_pair

FILTER_KEYS = ("owner", "terrain", "min_garrison", "max_garrison",
               "min_resource", "max_resource", "min_tech", "max_tech")


def decode_filter(tokens):
    """Decode predicates while rejecting duplicates and unknown keys."""
    spec = {}
    for token in tokens:
        key, value = split_pair(token)
        if key not in FILTER_KEYS or key in spec:
            raise DomainError("ARG")
        if key == "terrain":
            terrain = value.lower()
            if terrain not in TERRAINS:
                raise DomainError("ARG")
            spec[key] = terrain
        elif key == "owner":
            spec[key] = bounded_int(value, 0, 2)
        else:
            spec[key] = bounded_int(value, 0, 1000000)
    return spec


def matches(province, spec):
    """Evaluate every supplied predicate with short-circuit logic."""
    if "owner" in spec and province.owner != spec["owner"]:
        return False
    if "terrain" in spec and province.terrain != spec["terrain"]:
        return False
    if "min_garrison" in spec and province.garrison < spec["min_garrison"]:
        return False
    if "max_garrison" in spec and province.garrison > spec["max_garrison"]:
        return False
    if "min_resource" in spec and province.resource < spec["min_resource"]:
        return False
    if "max_resource" in spec and province.resource > spec["max_resource"]:
        return False
    if "min_tech" in spec and province.tech < spec["min_tech"]:
        return False
    if "max_tech" in spec and province.tech > spec["max_tech"]:
        return False
    return True


def filter_provinces(registry, spec):
    """Scan the id-ordered registry and retain matching provinces."""
    return [province for province in registry.ordered()
            if matches(province, spec)]


def render_filter(registry, tokens):
    """Format a FILTER response as count plus canonical province rows."""
    spec = decode_filter(tokens)
    found = filter_provinces(registry, spec)
    lines = ["COUNT %d" % len(found)]
    for province in found:
        lines.append("PROV %d %s %d %d %d %d" % (
            province.pid, province.terrain, province.owner,
            province.garrison, province.resource, province.tech))
    return lines


def top_provinces(registry, limit):
    """Rank by score, garrison, then id and return at most limit rows."""
    ranked = sorted(registry.ordered(),
                    key=lambda province: (-province.score(),
                                          -province.garrison, province.pid))
    return ranked[:limit]
