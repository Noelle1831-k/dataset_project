"""State transitions for spawn, movement, blaster fire and upgrades."""

import history
import parser
import query
import store

UPGRADE_COST = {"HULL": 30, "FUEL": 15, "BLASTER": 50}
UPGRADE_STEP = {"HULL": 10, "FUEL": 20, "BLASTER": 1}
UPGRADE_CAP = {"HULL": store.HULL_CAP, "FUEL": store.FUEL_CAP, "BLASTER": store.LEVEL_CAP}


def guard(state):
    if state["over"]:
        return "ERR GAME_OVER"
    return None


def op_spawn(state, hist, args):
    blocked = guard(state)
    if blocked is not None:
        return blocked
    if len(args) != 5:
        return parser.fail("ARGS")
    eid = parser.parse_id(args[0])
    if eid is None:
        return parser.fail("SYNTAX")
    x = parser.bounded_uint(args[1], 0, state["width"] - 1)
    y = parser.bounded_uint(args[2], 0, state["height"] - 1)
    hp = parser.bounded_uint(args[3], 1, 9999)
    value = parser.bounded_uint(args[4], 0, 9999)
    if x is None or y is None or hp is None or value is None:
        return parser.fail("DOMAIN")
    if store.find_enemy(state, eid) is not None:
        return parser.fail("DUPLICATE")
    history.record(hist, state)
    state["enemies"].append(store.new_enemy(eid, x, y, hp, value))
    return "OK SPAWN " + eid


def op_move(state, hist, args):
    blocked = guard(state)
    if blocked is not None:
        return blocked
    if len(args) != 2:
        return parser.fail("ARGS")
    dx = parser.bounded(args[0], -10, 10)
    dy = parser.bounded(args[1], -10, 10)
    if dx is None or dy is None:
        return parser.fail("DOMAIN")
    cost = abs(dx) + abs(dy)
    if cost > state["fuel"]:
        return parser.fail("FUEL")
    history.record(hist, state)
    state["fuel"] -= cost
    state["tick"] += 1
    state["px"] = store.clamp(state["px"] + dx, 0, state["width"] - 1)
    state["py"] = store.clamp(state["py"] + dy, 0, state["height"] - 1)
    for enemy in store.alive_enemies(state):
        if query.chebyshev(enemy["x"], enemy["y"], state["px"], state["py"]) <= 1:
            damage = enemy["hp"]
            if damage < 2:
                damage = 2
            state["hull"] -= damage
            state["collisions"] += 1
    if state["hull"] <= 0:
        state["hull"] = 0
        state["over"] = True
    return "OK MOVE {} {} {}".format(state["px"], state["py"], state["hull"])


def op_fire(state, hist, args):
    blocked = guard(state)
    if blocked is not None:
        return blocked
    if len(args) != 1:
        return parser.fail("ARGS")
    eid = parser.parse_id(args[0])
    if eid is None:
        return parser.fail("SYNTAX")
    enemy = store.find_enemy(state, eid)
    if enemy is None or not enemy["alive"]:
        return parser.fail("NO_TARGET")
    reach = 2 + state["level"]
    if query.chebyshev(enemy["x"], enemy["y"], state["px"], state["py"]) > reach:
        return parser.fail("RANGE")
    history.record(hist, state)
    enemy["alive"] = False
    state["kills"] += 1
    state["score"] += enemy["value"] + 2 * enemy["hp"]
    state["credits"] += enemy["value"]
    state["tick"] += 1
    if state["kills"] % 5 == 0 and state["level"] < store.LEVEL_CAP:
        state["level"] += 1
    return "OK FIRE {} {}".format(eid, state["score"])


def op_upgrade(state, hist, args):
    blocked = guard(state)
    if blocked is not None:
        return blocked
    if len(args) != 2:
        return parser.fail("ARGS")
    kind = args[0].upper()
    if kind not in UPGRADE_COST:
        return parser.fail("DOMAIN")
    units = parser.bounded_uint(args[1], 1, 10)
    if units is None:
        return parser.fail("DOMAIN")
    cost = UPGRADE_COST[kind] * units
    if cost > state["credits"]:
        return parser.fail("CREDITS")
    if kind == "HULL" and state["hull"] >= store.HULL_CAP:
        return parser.fail("CAP")
    if kind == "FUEL" and state["fuel"] >= store.FUEL_CAP:
        return parser.fail("CAP")
    if kind == "BLASTER" and state["level"] >= store.LEVEL_CAP:
        return parser.fail("CAP")
    history.record(hist, state)
    state["credits"] -= cost
    state["tick"] += 1
    if kind == "HULL":
        state["hull"] = store.clamp(state["hull"] + UPGRADE_STEP[kind] * units, 0, store.HULL_CAP)
    elif kind == "FUEL":
        state["fuel"] = store.clamp(state["fuel"] + UPGRADE_STEP[kind] * units, 0, store.FUEL_CAP)
    else:
        state["level"] = store.clamp(state["level"] + units, 1, store.LEVEL_CAP)
    return "OK UPGRADE {} {}".format(kind, state["level"])
