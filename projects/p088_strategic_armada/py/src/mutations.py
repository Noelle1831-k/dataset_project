"""State transitions for construction, upgrades, movement and combat."""

import history
import parser
import store


def cmd_init(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    credits = parser.parse_bounded(args[0], 0, store.MAX_CREDITS)
    fuel = parser.parse_bounded(args[1], 0, store.MAX_FUEL)
    if credits is None or fuel is None:
        return ["ERR RANGE"]
    state.reset(credits, fuel)
    history.clear()
    return ["OK INIT ships=0 credits=%d fuel=%d" % (state.credits, state.fuel)]


def cmd_build(state, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    sid, cls, sector_text = args[0], args[1], args[2]
    if not parser.is_valid_id(sid):
        return ["ERR ARGS"]
    spec = store.class_spec(parser.parse_class(cls))
    if spec is None:
        return ["ERR CLASS"]
    sector = parser.parse_sector(sector_text)
    if sector is None or sector < 0:
        return ["ERR RANGE"]
    if state.find(sid) is not None:
        return ["ERR DUPLICATE"]
    cost = spec[0]
    if cost > state.credits:
        return ["ERR CREDITS"]
    history.record(state, "BUILD")
    state.credits -= cost
    ship = store.Ship(sid, parser.parse_class(cls), spec[1], spec[2], sector)
    state.add(ship)
    return ["OK BUILD %s %s power=%d hull=%d sector=%d credits=%d"
            % (ship.sid, ship.cls, ship.power, ship.hull, ship.sector, state.credits)]


def cmd_upgrade(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    sid = args[0]
    if not parser.is_valid_id(sid):
        return ["ERR ARGS"]
    points = parser.parse_bounded(args[1], 1, 10)
    if points is None:
        return ["ERR RANGE"]
    ship = state.find(sid)
    if ship is None:
        return ["ERR MISSING"]
    next_power = ship.power + points * 3
    if next_power > store.POWER_CAP:
        return ["ERR CAP"]
    cost = points * 40
    if cost > state.credits:
        return ["ERR CREDITS"]
    history.record(state, "UPGRADE")
    state.credits -= cost
    ship.power = next_power
    ship.hull += points * 2
    ship.upgrades += points
    return ["OK UPGRADE %s power=%d hull=%d credits=%d"
            % (ship.sid, ship.power, ship.hull, state.credits)]


def cmd_move(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    sid = args[0]
    if not parser.is_valid_id(sid):
        return ["ERR ARGS"]
    sector = parser.parse_sector(args[1])
    if sector is None or sector < 0:
        return ["ERR RANGE"]
    ship = state.find(sid)
    if ship is None:
        return ["ERR MISSING"]
    distance = ship.sector - sector
    if distance < 0:
        distance = -distance
    if distance == 0:
        return ["ERR SAME"]
    spec = store.class_spec(ship.cls)
    cost = distance * spec[3]
    if cost > state.fuel:
        return ["ERR FUEL"]
    history.record(state, "MOVE")
    state.fuel -= cost
    ship.sector = sector
    return ["OK MOVE %s sector=%d fuel=%d" % (ship.sid, ship.sector, state.fuel)]


def cmd_engage(state, args):
    if len(args) != 2:
        return ["ERR SYNTAX"]
    attacker_id, defender_id = args[0], args[1]
    if not parser.is_valid_id(attacker_id) or not parser.is_valid_id(defender_id):
        return ["ERR ARGS"]
    if attacker_id == defender_id:
        return ["ERR SELF"]
    attacker = state.find(attacker_id)
    defender = state.find(defender_id)
    if attacker is None or defender is None:
        return ["ERR MISSING"]
    if attacker.sector != defender.sector:
        return ["ERR SECTOR"]
    history.record(state, "ENGAGE")
    damage = (attacker.power + attacker.upgrades * 3) // 2 + 1
    counter = (defender.power + defender.upgrades * 2) // 2 + 1
    attacker.hull -= counter
    defender.hull -= damage
    bounty = 0
    defender_down = defender.hull <= 0
    attacker_down = attacker.hull <= 0
    if defender_down:
        bounty = defender.power * 2
        state.destroyed += 1
        state.remove(defender.sid)
    if attacker_down:
        state.destroyed += 1
        state.remove(attacker.sid)
    state.credits += bounty
    if defender_down and attacker_down:
        status = "MUTUAL"
    elif defender_down:
        status = "WIN"
    elif attacker_down:
        status = "LOSS"
    else:
        status = "HIT"
    return ["OK ENGAGE dmg=%d counter=%d status=%s" % (damage, counter, status)]
