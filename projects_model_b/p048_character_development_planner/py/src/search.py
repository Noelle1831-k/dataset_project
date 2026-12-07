"""Predicate filtering, roster scanning and multi-key top-K ranking."""

from domain import LVL_HIGH, LVL_LOW, ROLES
from lexer import Fault, read_enum, read_int, require_keys

FILTER_KEYS = ("ROLE", "MINLVL", "MAXLVL", "MINPOWER")
RANK_KEYS = ("METRIC", "K")
METRICS = ("power", "attr", "skill", "level")
MAX_POWER_ARG = 10000


def measure(character, metric):
    """Single integer reading for a leaderboard metric name."""
    if metric == "power":
        return character.power()
    if metric == "attr":
        return character.attr
    if metric == "skill":
        return character.skill
    if metric == "level":
        return character.lvl
    raise Fault("BAD_METRIC")


def apply_filter(registry, fields):
    """Select roster rows by role, level window and power floor."""
    require_keys(fields, FILTER_KEYS)
    role = read_enum(fields, "ROLE", ROLES, "BAD_ROLE") if "ROLE" in fields else None
    low = read_int(fields, "MINLVL", LVL_LOW, LVL_HIGH, required=False, default=LVL_LOW)
    high = read_int(fields, "MAXLVL", LVL_LOW, LVL_HIGH, required=False, default=LVL_HIGH)
    floor = read_int(fields, "MINPOWER", 0, MAX_POWER_ARG, required=False, default=0)
    if low > high:
        raise Fault("RANGE")
    rows = []
    for hero in registry.ordered():
        if role is not None and hero.role != role:
            continue
        if hero.lvl < low or hero.lvl > high:
            continue
        if hero.power() < floor:
            continue
        rows.append(hero)
    return {"role": role, "rows": rows}


def rank_top(registry, fields):
    """Stable top-K ranking: descending value, ascending id on ties."""
    require_keys(fields, RANK_KEYS)
    metric = read_enum(fields, "METRIC", METRICS, "BAD_METRIC")
    limit = read_int(fields, "K", 1, 20, required=False, default=3)
    pairs = [(hero.cid, measure(hero, metric)) for hero in registry.items.values()]
    pairs.sort(key=lambda pair: (-pair[1], pair[0]))
    return {"metric": metric, "ranked": pairs[:limit], "total": len(pairs)}


def scan_window(rows, low, high):
    """Count rows whose power falls inside an inclusive window."""
    total = 0
    for hero in rows:
        value = hero.power()
        if value >= low and value <= high:
            total += 1
    return total


def first_missing(rows, metric, limit):
    """Earliest row whose metric is below a threshold, else None."""
    for hero in rows:
        if measure(hero, metric) < limit:
            return hero.cid
    return None
