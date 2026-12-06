"""Predicate filtering and range scans over the arena player table."""


def alive(a):
    out = []
    for pid in a["players"]:
        p = a["players"][pid]
        if p["hp"] > 0:
            out.append(p)
    return out


def matches(p, squad, min_hp, max_hp, weapon_min):
    if p["hp"] < 1:
        return False
    if squad is not None and p["squad"] != squad:
        return False
    if min_hp is not None and p["hp"] < min_hp:
        return False
    if max_hp is not None and p["hp"] > max_hp:
        return False
    if weapon_min is not None and p["weapon"] < weapon_min:
        return False
    return True


def scan(a, squad=None, min_hp=None, max_hp=None, weapon_min=None):
    out = []
    for pid in a["players"]:
        p = a["players"][pid]
        if matches(p, squad, min_hp, max_hp, weapon_min):
            out.append(p)
    return out


def in_zone(a):
    out = []
    for pid in a["players"]:
        p = a["players"][pid]
        if p["hp"] < 1:
            continue
        if p["x"] < a["zw"] and p["y"] < a["zh"]:
            out.append(p)
    return out


def by_id_prefix(a, prefix):
    out = []
    for pid in a["players"]:
        if pid.startswith(prefix):
            out.append(a["players"][pid])
    return out


def count_matching(a, squad=None, min_hp=None):
    n = 0
    for pid in a["players"]:
        p = a["players"][pid]
        if matches(p, squad, min_hp, None, None):
            n += 1
    return n


def distinct_squads(players):
    seen = {}
    total = 0
    for p in players:
        name = p["squad"]
        if name not in seen:
            seen[name] = 1
            total += 1
    return total


def max_weapon(players):
    best = -1
    for p in players:
        if p["weapon"] > best:
            best = p["weapon"]
    return best
