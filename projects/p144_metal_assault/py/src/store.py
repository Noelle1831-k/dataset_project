"""Core containers: squad roster, enemy contacts, indexing and snapshots."""

AMMO_MAX = 30
MAX_TIER = 5
START_HP = 100
START_AMMO = 30
START_TIER = 1


def new_soldier(sid):
    return {
        "id": sid,
        "hp": START_HP,
        "ammo": START_AMMO,
        "tier": START_TIER,
        "score": 0,
        "shots": 0,
        "kills": 0,
    }


def new_enemy(eid, hp, threat, armor):
    return {
        "id": eid,
        "hp": hp,
        "maxhp": hp,
        "threat": threat,
        "armor": armor,
        "alive": True,
    }


def make_world(n, funds):
    soldiers = []
    for i in range(n):
        soldiers.append(new_soldier(i + 1))
    return {
        "inited": True,
        "funds": funds,
        "soldiers": soldiers,
        "enemies": [],
    }


def empty_world():
    return {"inited": False, "funds": 0, "soldiers": [], "enemies": []}


def find_soldier(world, sid):
    for s in world["soldiers"]:
        if s["id"] == sid:
            return s
    return None


def find_enemy(world, eid):
    for e in world["enemies"]:
        if e["id"] == eid:
            return e
    return None


def snapshot(world):
    snap = {
        "funds": world["funds"],
        "soldiers": [dict(s) for s in world["soldiers"]],
        "enemies": [dict(e) for e in world["enemies"]],
    }
    return snap


def restore(world, snap):
    world["funds"] = snap["funds"]
    world["soldiers"] = [dict(s) for s in snap["soldiers"]]
    world["enemies"] = [dict(e) for e in snap["enemies"]]


def living_enemies(world):
    result = []
    for e in world["enemies"]:
        if e["alive"]:
            result.append(e)
    return result


def squad_kills(world):
    total = 0
    for s in world["soldiers"]:
        total += s["kills"]
    return total


def squad_score(world):
    total = 0
    for s in world["soldiers"]:
        total += s["score"]
    return total
