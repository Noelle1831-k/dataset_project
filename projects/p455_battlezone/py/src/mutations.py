"""State transitions for deployment, power-ups, movement and combat."""

from parser import EngineError, expect_args, parse_id, parse_int, parse_kind
from parser import parse_team, parse_type
import store

MAX_TANKS = 200
MAX_POWERS = 100


def init_arena(state, args):
    """Validate INIT coordinates and reset the arena in place."""
    expect_args(args, 2)
    width = parse_int(args[0], 2, 80)
    height = parse_int(args[1], 2, 80)
    store.initialize(state, width, height)
    return "OK INIT {} {}".format(width, height)


def deploy(state, args):
    """Create a tank after checking identity, class and occupancy rules."""
    expect_args(args, 5)
    store.require_ready(state)
    entity_id = parse_id(args[0])
    team = parse_team(args[1])
    x = parse_int(args[2], 0, state["w"] - 1)
    y = parse_int(args[3], 0, state["h"] - 1)
    kind = parse_type(args[4])
    if store.find_tank(state, entity_id) is not None:
        raise EngineError("ID")
    if len(state["tanks"]) >= MAX_TANKS:
        raise EngineError("FULL")
    store.add_tank(state, store.make_tank(entity_id, team, x, y, kind))
    return "OK DEPLOY {}".format(entity_id)


def drop(state, args):
    """Place a collectible supply on an empty grid coordinate."""
    expect_args(args, 4)
    store.require_ready(state)
    power_id = parse_id(args[0])
    x = parse_int(args[1], 0, state["w"] - 1)
    y = parse_int(args[2], 0, state["h"] - 1)
    kind = parse_kind(args[3])
    if store.find_power(state, power_id) is not None:
        raise EngineError("ID")
    if len(state["powers"]) >= MAX_POWERS:
        raise EngineError("FULL")
    power = {"id": power_id, "x": x, "y": y, "kind": kind}
    store.add_power(state, power)
    return "OK DROP {}".format(power_id)


def resolve_power(tank, power):
    """Apply one supply effect and return the message suffix."""
    kind = power["kind"]
    if kind == "REP":
        tank["hp"] = min(tank["maxhp"], tank["hp"] + 25)
    elif kind == "AMMO":
        tank["ammo"] = min(9, tank["ammo"] + 3)
    else:
        tank["shield"] = min(3, tank["shield"] + 1)
    return " PICK {} {}".format(power["id"], kind)


def move(state, args):
    """Translate a tank and automatically collect the destination supply."""
    expect_args(args, 3)
    store.require_ready(state)
    entity_id = parse_id(args[0])
    dx = parse_int(args[1], -3, 3)
    dy = parse_int(args[2], -3, 3)
    if dx == 0 and dy == 0:
        raise EngineError("ARG")
    tank = store.find_tank(state, entity_id)
    if tank is None:
        raise EngineError("NOTFOUND")
    nx = tank["x"] + dx
    ny = tank["y"] + dy
    if nx < 0 or nx >= state["w"] or ny < 0 or ny >= state["h"]:
        raise EngineError("BOUNDS")
    if store.tank_at(state, nx, ny, entity_id) is not None:
        raise EngineError("OCCUPIED")
    tank["x"] = nx
    tank["y"] = ny
    suffix = ""
    power = store.power_at(state, nx, ny)
    if power is not None:
        store.remove_power(state, power["id"])
        suffix = resolve_power(tank, power)
    return "OK MOVE {} {} {}{}".format(entity_id, nx, ny, suffix)


def fire(state, args):
    """Resolve one deterministic shot through shields and armor."""
    expect_args(args, 2)
    store.require_ready(state)
    shooter_id = parse_id(args[0])
    target_id = parse_id(args[1])
    shooter = store.find_tank(state, shooter_id)
    target = store.find_tank(state, target_id)
    if shooter is None or target is None:
        raise EngineError("NOTFOUND")
    if shooter_id == target_id:
        raise EngineError("SELF")
    if shooter["team"] == target["team"]:
        raise EngineError("FRIENDLY")
    if shooter["ammo"] <= 0:
        raise EngineError("AMMO")
    distance = abs(shooter["x"] - target["x"]) + abs(shooter["y"] - target["y"])
    if distance > shooter["range"]:
        raise EngineError("RANGE")
    shooter["ammo"] -= 1
    residual = shooter["attack"]
    if target["shield"] > 0:
        target["shield"] -= 1
        residual -= min(residual, 6)
    damage = max(0, residual - target["armor"])
    applied = min(damage, target["hp"])
    target["hp"] -= applied
    shooter["damage"] += applied
    state["team_damage"][shooter["team"]] += applied
    message = "OK FIRE {} {} {}".format(shooter_id, target_id, applied)
    if target["hp"] <= 0:
        store.remove_tank(state, target_id)
        state["destroyed"] += 1
        state["team_kills"][shooter["team"]] += 1
        shooter["kills"] += 1
        message += " DESTROYED"
    return message
