import history
import store

ATTACK_RANGE = 5


def _distance(a, b):
    dx = a["x"] - b["x"]
    dy = a["y"] - b["y"]
    if dx < 0:
        dx = -dx
    if dy < 0:
        dy = -dy
    return dx if dx > dy else dy


def _retaliate(state):
    """Every in-range living enemy fires once after an action tick."""
    ship = state["ship"]
    incoming = 0
    for entity in state["entities"]:
        if entity["kind"] != "E" or entity["hp"] <= 0 or entity["threat"] <= 0:
            continue
        if _distance(entity, ship) > ATTACK_RANGE:
            continue
        hit = entity["threat"]
        incoming += hit
        absorbed = ship["shield"] if ship["shield"] < hit else hit
        ship["shield"] -= absorbed
        remaining = hit - absorbed
        ship["hull"] -= remaining
        if ship["hull"] < 0:
            ship["hull"] = 0
    state["damage"] += incoming


def _advance(state):
    state["tick"] += 1
    _retaliate(state)


def init_game(hull, energy, shield_value, laser):
    return store.make_state(hull, energy, shield_value, laser)


def spawn(state, kind, entity_id, x_value, y_value, hp, threat):
    if store.ship_down(state):
        return "SHIP_DOWN"
    if store.find_index(state, entity_id) >= 0:
        return "DUP"
    if kind == "E":
        if hp < 1 or hp > 100 or threat < 0 or threat > 20:
            return "DOMAIN"
    elif kind == "O":
        if hp < 1 or hp > 20 or threat != 0:
            return "DOMAIN"
    else:
        if hp < 1 or hp > 10 or threat < 1 or threat > 3:
            return "DOMAIN"
    if len(state["entities"]) >= store.MAX_ENTITIES:
        return "CAP"
    history.push(state)
    store.add_entity(state, kind, entity_id, x_value, y_value, hp, threat)
    return None


def fire(state, entity_id, power):
    if store.ship_down(state):
        return {"err": "SHIP_DOWN"}
    index = store.find_index(state, entity_id)
    if index < 0:
        return {"err": "NO_TARGET"}
    target = state["entities"][index]
    if target["kind"] != "E":
        return {"err": "NO_TARGET"}
    cost = power * 2
    if state["ship"]["energy"] < cost:
        return {"err": "ENERGY"}
    history.push(state)
    state["ship"]["energy"] -= cost
    damage = state["ship"]["laser"] * power + 2
    target["hp"] -= damage
    killed = target["hp"] <= 0
    if killed:
        state["score"] += target["max_hp"] * 5 + target["threat"] * 10 + state["tick"]
        state["kills"] += 1
        killed_id = target["id"]
        store.remove_index(state, index)
    else:
        killed_id = None
    _advance(state)
    return {
        "id": entity_id,
        "damage": damage,
        "hp": 0 if killed else target["hp"],
        "killed": killed,
        "killed_id": killed_id,
    }


def move(state, dx, dy):
    if store.ship_down(state):
        return {"err": "SHIP_DOWN"}
    ship = state["ship"]
    nx = ship["x"] + dx
    ny = ship["y"] + dy
    if nx < -100 or nx > 100 or ny < -100 or ny > 100:
        return {"err": "BOUNDS"}
    occupant = store.find_at(state, nx, ny)
    if occupant is not None and occupant["kind"] != "P":
        return {"err": "BLOCKED"}
    history.push(state)
    collected = None
    if occupant is not None:
        collected = occupant["id"]
        amount = occupant["hp"]
        mode = occupant["threat"]
        if mode == 1:
            ship["laser"] = min(store.LASER_CAP, ship["laser"] + amount)
        elif mode == 2:
            ship["shield"] = min(store.SHIELD_CAP, ship["shield"] + amount)
        else:
            ship["energy"] = min(ship["max_energy"], ship["energy"] + amount)
        state["score"] += amount * 5
        store.remove_index(state, store.find_index(state, collected))
    ship["x"] = nx
    ship["y"] = ny
    _advance(state)
    return {"collected": collected, "x": nx, "y": ny}


def raise_shield(state, amount):
    if store.ship_down(state):
        return "SHIP_DOWN"
    ship = state["ship"]
    if ship["shield"] + amount > store.SHIELD_CAP:
        return "CAP"
    if ship["energy"] < amount * 2:
        return "ENERGY"
    history.push(state)
    ship["energy"] -= amount * 2
    ship["shield"] += amount
    _advance(state)
    return None
