"""Predicate filtering, range scans, multi-key sorting and top-K ranks."""

from lexer import decode_front, decode_id, decode_kind, decode_pairs, decode_uint
from domain import DESTROYED, DEPLOYED, RESERVE


class SearchError(Exception):
    """Filter rejection carrying a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


STATUSES = (RESERVE, DEPLOYED, DESTROYED)
ALLOWED_KEYS = ("kind", "front", "min_power", "max_power", "status", "id")


def build_criteria(tokens):
    """Validate FILTER key=value arguments into typed criteria."""
    pairs = decode_pairs(tokens)
    criteria = {}
    for key, value in pairs.items():
        if key not in ALLOWED_KEYS:
            raise SearchError("BAD_FILTER")
        if key == "kind":
            criteria["kind"] = decode_kind(value)
        elif key == "front":
            criteria["front"] = decode_front(value)
        elif key == "status":
            if value not in STATUSES:
                raise SearchError("BAD_FILTER")
            criteria["status"] = value
        elif key == "id":
            criteria["id"] = decode_id(value)
        else:
            criteria[key] = decode_uint(value, 0, 20000)
    if "min_power" in criteria and "max_power" in criteria:
        if criteria["min_power"] > criteria["max_power"]:
            raise SearchError("BAD_FILTER")
    return criteria


def matches(unit, criteria):
    """Evaluate a unit against every criteria clause (short-circuit AND)."""
    if "id" in criteria and unit.uid != criteria["id"]:
        return False
    if "kind" in criteria and unit.kind != criteria["kind"]:
        return False
    if "status" in criteria and unit.status != criteria["status"]:
        return False
    if "front" in criteria and unit.front != criteria["front"]:
        return False
    power = unit.power()
    if "min_power" in criteria and power < criteria["min_power"]:
        return False
    if "max_power" in criteria and power > criteria["max_power"]:
        return False
    return True


def sort_key(unit):
    """Descending power, then ascending identifier tie-break."""
    return (-unit.power(), unit.uid)


def filter_units(reg, criteria):
    """Return matching units in canonical leaderboard order."""
    selected = [u for u in reg.ordered() if matches(u, criteria)]
    selected.sort(key=sort_key)
    return selected


def top_units(reg, count):
    """Top-K live units by power, excluding destroyed wrecks."""
    candidates = [u for u in reg.ordered() if u.status != DESTROYED]
    candidates.sort(key=sort_key)
    return candidates[:count]
