"""Combat and movement state transitions with invariant checks."""

import store


def weapons_table():
    return store.WEAPONS


def engage(state, enemy_id, weapon):
    if state["down"] == 1:
        return "ERR DOWN"
    base = store.WEAPONS.get(weapon)
    if base is None:
        return "ERR WEAPON"
    enemy = store.find_enemy(state, enemy_id)
    if enemy is None or enemy["alive"] == 0:
        return "ERR NO_TARGET"
    bonus = (state["stealth"] + state["level"]) // 8
    net = base + bonus - enemy["armor"]
    if net < 1:
        net = 1
    if net >= enemy["hp"]:
        enemy["hp"] = 0
        enemy["alive"] = 0
        state["defeated"] += 1
        state["score"] += enemy["threat"] + 5 * state["level"]
        state["energy"] -= 2
        if state["energy"] < 0:
            state["energy"] = 0
        state["stealth"] += 2
        if state["stealth"] > 100:
            state["stealth"] = 100
        state["tick"] += 1
        if state["energy"] == 0:
            state["down"] = 1
        return "OK ENGAGE KILL %d dmg=%d score=%d" % (
            enemy["id"],
            net,
            state["score"],
        )
    enemy["hp"] -= net
    state["energy"] -= (enemy["armor"] + 1) * 2
    if state["energy"] < 0:
        state["energy"] = 0
    state["stealth"] -= 3
    if state["stealth"] < 0:
        state["stealth"] = 0
    state["tick"] += 1
    if state["energy"] == 0:
        state["down"] = 1
    return "OK ENGAGE HIT %d dmg=%d hp=%d" % (enemy["id"], net, enemy["hp"])


def move(state, steps):
    if state["down"] == 1:
        return "ERR DOWN"
    if steps < 1 or steps > 99:
        return "ERR RANGE"
    target = state["position"] + steps
    if target > store.rooms_for(state["level"]):
        return "ERR BOUNDS"
    cost = steps * 2 + (steps * state["level"]) // 5
    if state["energy"] < cost:
        return "ERR ENERGY"
    state["position"] = target
    state["energy"] -= cost
    state["stealth"] -= steps
    if state["stealth"] < 0:
        state["stealth"] = 0
    state["score"] += steps * 2
    trap = 0
    if target % 7 == 0:
        trap = state["level"] * 3
        state["energy"] -= trap
        if state["energy"] < 0:
            state["energy"] = 0
    state["tick"] += 1
    if state["energy"] == 0:
        state["down"] = 1
    return "OK MOVE pos=%d energy=%d stealth=%d trap=%d" % (
        state["position"],
        state["energy"],
        state["stealth"],
        trap,
    )
