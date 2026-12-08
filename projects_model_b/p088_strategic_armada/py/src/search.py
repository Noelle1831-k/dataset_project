"""Predicate filtering, stable multi-key sorting, and top-K views."""
from __future__ import annotations
from domain import CLASS_FACTORS, STATUSES, Ship
from lexer import InputError, parse_identifier, parse_int, parse_kv
from registry import Registry

FILTER_KEYS = {"class", "id", "status", "minattack", "maxattack", "minshield",
               "maxshield", "minhull", "maxhull", "sort", "desc", "limit"}
SORT_FIELDS = {"attack", "shield", "speed", "hull", "id", "class", "status"}

def apply_filter(registry: Registry, tokens: list[str]) -> list[str]:
    """Validate, filter, sort, and render a fleet query."""
    opts = parse_kv(tokens, FILTER_KEYS)
    cls = opts.get("class", "any").lower()
    if cls != "any" and cls not in CLASS_FACTORS:
        raise InputError("ARG")
    status = opts.get("status", "any").lower()
    if status != "any" and status not in STATUSES:
        raise InputError("ARG")
    ident = parse_identifier(opts["id"]) if "id" in opts else None
    min_attack = parse_int(opts.get("minattack", "0"), 0, 300)
    max_attack = parse_int(opts.get("maxattack", "300"), 0, 300)
    min_shield = parse_int(opts.get("minshield", "0"), 0, 300)
    max_shield = parse_int(opts.get("maxshield", "300"), 0, 300)
    min_hull = parse_int(opts.get("minhull", "0"), 0, 9999)
    max_hull = parse_int(opts.get("maxhull", "9999"), 0, 9999)
    if min_attack > max_attack or min_shield > max_shield or min_hull > max_hull:
        raise InputError("RANGE")
    sort_field = opts.get("sort", "id").lower()
    if sort_field not in SORT_FIELDS:
        raise InputError("ARG")
    desc = parse_int(opts.get("desc", "0"), 0, 1)
    limit = parse_int(opts.get("limit", "64"), 1, 64)
    picked: list[Ship] = []
    for ship in registry.all_ships():
        if cls != "any" and ship.cls != cls:
            continue
        if status != "any" and ship.status != status:
            continue
        if ident is not None and ship.ident != ident:
            continue
        if not (min_attack <= ship.attack <= max_attack):
            continue
        if not (min_shield <= ship.shield <= max_shield):
            continue
        if not (min_hull <= ship.hull <= max_hull):
            continue
        picked.append(ship)
    picked.sort(key=lambda ship: ship.ident)
    attr = {"class": "cls", "id": "ident"}.get(sort_field, sort_field)
    picked.sort(key=lambda ship: getattr(ship, attr), reverse=bool(desc))
    picked = picked[:limit]
    lines = [f"SHIP {s.ident} {s.cls} attack={s.attack} shield={s.shield} "
             f"speed={s.speed} hull={s.hull} status={s.status} sector={s.sector}" for s in picked]
    lines.append(f"COUNT {len(picked)}")
    return lines
