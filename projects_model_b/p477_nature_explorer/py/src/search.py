"""Predicate filtering, confidence range scans and multi-key ranking."""

from domain import HABITATS, KINDS, CONF_LOW, CONF_HIGH
from lexer import to_int, pick_enum

REPORT_KEYS = ("habitat", "kind", "min_conf", "max_conf")
RANK_KEYS = ("habitat", "kind")


def parse_filters(kv, allowed=REPORT_KEYS):
    """Decode optional filters; returns (ok, filter-dict) or (False, None)."""
    filters = {"habitat": None, "kind": None, "min_conf": None, "max_conf": None}
    for key in kv:
        if key not in allowed:
            return False, None
    if "habitat" in kv:
        habitat = pick_enum(kv["habitat"], HABITATS)
        if habitat is None:
            return False, None
        filters["habitat"] = habitat
    if "kind" in kv:
        kind = pick_enum(kv["kind"], KINDS)
        if kind is None:
            return False, None
        filters["kind"] = kind
    if "min_conf" in kv:
        ok, low = to_int(kv["min_conf"], CONF_LOW, CONF_HIGH)
        if not ok:
            return False, None
        filters["min_conf"] = low
    if "max_conf" in kv:
        ok, high = to_int(kv["max_conf"], CONF_LOW, CONF_HIGH)
        if not ok:
            return False, None
        filters["max_conf"] = high
    low, high = filters["min_conf"], filters["max_conf"]
    if low is not None and high is not None and low > high:
        return False, None
    return True, filters


def select_observations(registry, filters):
    """Scan all sightings, keeping those that satisfy every predicate."""
    chosen = []
    for observation in registry.all_observations():
        species = registry.get_species(observation.sid)
        if species is None:
            continue
        if filters["habitat"] is not None and species.habitat != filters["habitat"]:
            continue
        if filters["kind"] is not None and species.kind != filters["kind"]:
            continue
        if filters["min_conf"] is not None and observation.conf < filters["min_conf"]:
            continue
        if filters["max_conf"] is not None and observation.conf > filters["max_conf"]:
            continue
        chosen.append(observation)
    return chosen


def rank_species(registry, limit, filters):
    """Aggregate points per species, ordered by points, rarity, then sid."""
    rows = []
    for sid in registry.species:
        species = registry.get_species(sid)
        if filters["habitat"] is not None and species.habitat != filters["habitat"]:
            continue
        if filters["kind"] is not None and species.kind != filters["kind"]:
            continue
        bucket = registry.observations_for(sid)
        if not bucket:
            continue
        points = 0
        for observation in bucket:
            points += observation.points
        rows.append({"sid": sid, "name": species.name, "rarity": species.rarity,
                     "points": points, "observations": len(bucket)})
    rows.sort(key=lambda row: (-row["points"], -row["rarity"], row["sid"]))
    return rows[:limit]
