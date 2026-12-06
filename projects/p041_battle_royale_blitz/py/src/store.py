"""Arena container: player records, lookups, zone geometry and bounds."""


def new_player(pid, x, y, hp, squad):
    return {"id": pid, "x": x, "y": y, "hp": hp, "kills": 0,
            "weapon": 0, "vest": 0, "squad": squad}


def new_arena(n):
    return {"n": n, "zw": n, "zh": n, "players": {}, "hist": [],
            "kills": 0, "turns": 0}


def has_arena(a):
    return a is not None and a.get("n", 0) > 0


def in_bounds(a, x, y):
    n = a["n"]
    if x < 0 or y < 0:
        return False
    if x >= n or y >= n:
        return False
    return True


def in_zone(a, x, y):
    if x < 0 or y < 0:
        return False
    if x >= a["zw"] or y >= a["zh"]:
        return False
    return True


def clamp(v, lo, hi):
    if v < lo:
        return lo
    if v > hi:
        return hi
    return v


def get_player(a, pid):
    return a["players"].get(pid)


def has_player(a, pid):
    return pid in a["players"]


def count_alive(a):
    total = 0
    for pid in a["players"]:
        if a["players"][pid]["hp"] > 0:
            total += 1
    return total


def total_kills(a):
    return a["kills"]


def alive_players(a):
    out = []
    for pid in a["players"]:
        p = a["players"][pid]
        if p["hp"] > 0:
            out.append(p)
    return out


def remove_player(a, pid):
    if pid in a["players"]:
        del a["players"][pid]
        return True
    return False


def chebyshev(p, q):
    dx = p["x"] - q["x"]
    dy = p["y"] - q["y"]
    if dx < 0:
        dx = -dx
    if dy < 0:
        dy = -dy
    if dx > dy:
        return dx
    return dy


def zone_damage(a, dmg):
    doomed = []
    for pid in a["players"]:
        p = a["players"][pid]
        if not in_zone(a, p["x"], p["y"]):
            p["hp"] -= dmg
            if p["hp"] < 0:
                p["hp"] = 0
            if p["hp"] == 0:
                doomed.append(pid)
    for pid in doomed:
        remove_player(a, pid)
    return len(doomed)
