"""Validated state transitions for deployment, travel and combat."""

from parser import parse_bounded, parse_int
from store import Ship, add_ship, find_ship, planet_value


def deploy(state, history, args):
    if len(args) != 5:
        return "ERR BAD_ARG"
    ship_id = parse_bounded(args[0], 1, 999999)
    planet = parse_bounded(args[1], 1, state.planet_count)
    attack = parse_bounded(args[2], 1, 999)
    hull = parse_bounded(args[3], 1, 999)
    fuel = parse_bounded(args[4], 0, 999)
    if ship_id is None or planet is None or attack is None or hull is None or fuel is None:
        return "ERR BAD_ARG"
    if find_ship(state, ship_id) is not None:
        return "ERR DUP_SHIP"
    if len(state.ships) >= state.capacity():
        return "ERR CAPACITY"
    history.record(state)
    add_ship(state, Ship(ship_id, planet, attack, hull, fuel))
    return "OK DEPLOY %d %d" % (ship_id, planet)


def move(state, history, args):
    if len(args) != 2:
        return "ERR BAD_ARG"
    ship_id = parse_int(args[0])
    dest = parse_int(args[1])
    if ship_id is None or dest is None:
        return "ERR BAD_ARG"
    ship = find_ship(state, ship_id)
    if ship is None:
        return "ERR UNKNOWN_SHIP"
    if dest < 1 or dest > state.planet_count:
        return "ERR PLANET"
    if not ship.alive:
        return "ERR DEAD"
    if ship.planet == dest:
        return "ERR SAME_PLANET"
    direct = abs(ship.planet - dest)
    hops = min(direct, state.planet_count - direct)
    cost = hops * 2 + 1
    if ship.fuel < cost:
        return "ERR FUEL"
    history.record(state)
    ship.fuel -= cost
    ship.planet = dest
    return "OK MOVE %d %d %d" % (ship_id, dest, cost)


def engage(state, history, args):
    if len(args) != 2:
        return "ERR BAD_ARG"
    attacker_id = parse_int(args[0])
    target_id = parse_int(args[1])
    if attacker_id is None or target_id is None:
        return "ERR BAD_ARG"
    attacker = find_ship(state, attacker_id)
    target = find_ship(state, target_id)
    if attacker is None or target is None:
        return "ERR UNKNOWN_SHIP"
    if attacker_id == target_id:
        return "ERR SELF"
    if not attacker.alive or not target.alive:
        return "ERR DEAD"
    if attacker.planet != target.planet:
        return "ERR RANGE"
    history.record(state)
    defense = planet_value(target.planet, state.planet_count) // 2
    damage = attacker.attack + attacker.kills * 2 - defense
    if damage < 1:
        damage = 1
    target.hull -= damage
    destroyed = 0
    if target.hull <= 0:
        target.hull = 0
        target.alive = 0
        attacker.kills += 1
        destroyed = 1
    return "OK ENGAGE %d %d %d %d" % (attacker_id, target_id, damage, destroyed)
