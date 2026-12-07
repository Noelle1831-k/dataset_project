"""State transitions for deployment, movement and tactical combat."""

import parser
import store


def deploy(world, tokens):
    if len(tokens) != 6:
        return "ERR ARGS"
    unit_id = parser.parse_positive(tokens[1])
    if unit_id is None or unit_id > 1000000:
        return "ERR ID"
    if not parser.valid_name(tokens[2]):
        return "ERR NAME"
    power = parser.parse_positive(tokens[3])
    if power is None or power > 1000:
        return "ERR POWER"
    sector = parser.parse_positive(tokens[4])
    if sector is None or sector > world["sectors"]:
        return "ERR SECTOR"
    cost = parser.parse_non_negative(tokens[5])
    if cost is None:
        return "ERR COST"
    if store.find_unit(world, unit_id) is not None:
        return "ERR DUP"
    if cost > world["supply_left"]:
        return "ERR SUPPLY"
    if len(world["units"]) >= store.MAX_UNITS:
        return "ERR CAPACITY"
    unit = store.add_unit(world, unit_id, tokens[2], power, sector, cost)
    return "OK DEPLOY %d %s" % (unit["id"], unit["name"])


def move(world, tokens):
    if len(tokens) != 3:
        return "ERR ARGS"
    unit_id = parser.parse_positive(tokens[1])
    if unit_id is None:
        return "ERR ID"
    unit = store.find_unit(world, unit_id)
    if unit is None:
        return "ERR ID"
    if unit["status"] != store.ACTIVE:
        return "ERR STATUS"
    sector = parser.parse_positive(tokens[2])
    if sector is None or sector > world["sectors"]:
        return "ERR SECTOR"
    if sector == unit["sector"]:
        return "ERR SAME"
    unit["sector"] = sector
    return "OK MOVE %d %d" % (unit["id"], sector)


def resolve_combat(attacker, target):
    diff = attacker["power"] - target["power"]
    if diff > 2:
        cut = target["power"] // 5
        target["status"] = store.DEFEATED
        attacker["power"] = max(1, attacker["power"] - cut)
        return "WIN"
    elif diff >= -2:
        attacker["power"] = max(1, attacker["power"] - 5)
        target["power"] = max(1, target["power"] - 5)
        return "DRAW"
    else:
        attacker["power"] = max(1, attacker["power"] - 15)
        return "LOSE"


def act(world, tokens):
    if len(tokens) != 3:
        return "ERR ARGS"
    attacker_id = parser.parse_positive(tokens[1])
    target_id = parser.parse_positive(tokens[2])
    if attacker_id is None or target_id is None:
        return "ERR ID"
    attacker = store.find_unit(world, attacker_id)
    target = store.find_unit(world, target_id)
    if attacker is None or target is None:
        return "ERR ID"
    if attacker_id == target_id:
        return "ERR TARGET"
    if attacker["status"] != store.ACTIVE or target["status"] != store.ACTIVE:
        return "ERR STATUS"
    if attacker["sector"] != target["sector"]:
        return "ERR RANGE"
    result = resolve_combat(attacker, target)
    return "OK ACT %d %d %s" % (attacker_id, target_id, result)
