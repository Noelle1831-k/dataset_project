"""Roster creation, training, and deterministic combat transitions."""

from parser import bounded, parse_role, parse_weapon, weapon_stats
from store import Fighter


ERR_NO_INIT = "ERR NO_INIT"
ERR_ARGS = "ERR ARGS"
ERR_DOMAIN = "ERR DOMAIN"
ERR_DUP_ID = "ERR DUP_ID"
ERR_CAPACITY = "ERR CAPACITY"
ERR_NOT_FOUND = "ERR NOT_FOUND"
ERR_ROLE = "ERR ROLE"
ERR_AMMO = "ERR AMMO"
ERR_TARGET = "ERR TARGET"


def add(game, hist, args):
    if not game.active:
        return ERR_NO_INIT
    if len(args) != 5:
        return ERR_ARGS
    ident = bounded(args[0], 1, 9999)
    role = parse_role(args[1])
    hp = bounded(args[2], 1, 500)
    ammo = bounded(args[3], 0, 50)
    power = bounded(args[4], 0, 100)
    if ident is None or hp is None or ammo is None or power is None:
        return ERR_ARGS
    if role is None:
        return ERR_DOMAIN
    if game.find(ident) is not None:
        return ERR_DUP_ID
    if game.count() >= game.capacity:
        return ERR_CAPACITY
    hist.push(game, "ADD")
    game.insert(Fighter(ident, role, hp, ammo, power))
    return "OK ADD " + str(ident)


def train(game, hist, args):
    if not game.active:
        return ERR_NO_INIT
    if len(args) != 3:
        return ERR_ARGS
    ident = bounded(args[0], 1, 9999)
    power_delta = bounded(args[1], -100, 100)
    ammo_delta = bounded(args[2], -100, 100)
    if ident is None or power_delta is None or ammo_delta is None:
        return ERR_ARGS
    fighter = game.find(ident)
    if fighter is None:
        return ERR_NOT_FOUND
    hist.push(game, "TRAIN")
    fighter.power = min(100, max(0, fighter.power + power_delta))
    fighter.ammo = min(50, max(0, fighter.ammo + ammo_delta))
    return "OK TRAIN " + str(ident) + " " + str(fighter.power) + " " + str(fighter.ammo)


def shoot(game, hist, args):
    if not game.active:
        return ERR_NO_INIT
    if len(args) != 4:
        return ERR_ARGS
    attacker_id = bounded(args[0], 1, 9999)
    target_id = bounded(args[1], 1, 9999)
    weapon = parse_weapon(args[2])
    distance = bounded(args[3], 1, 40)
    if attacker_id is None or target_id is None:
        return ERR_ARGS
    if weapon is None or distance is None:
        return ERR_DOMAIN
    if attacker_id == target_id:
        return ERR_TARGET
    attacker = game.find(attacker_id)
    target = game.find(target_id)
    if attacker is None or target is None:
        return ERR_NOT_FOUND
    if attacker.role == "CIVILIAN":
        return ERR_ROLE
    spec = weapon_stats(weapon)
    cost = spec[0]
    if attacker.ammo < cost:
        return ERR_AMMO

    hist.push(game, "SHOOT")
    old_ammo = attacker.ammo
    old_power = attacker.power
    attacker.ammo -= cost
    attack = old_power * 4 + old_ammo * 3 + spec[2]
    defense = target.power * 2 + distance * 9 + target.hp // 12
    in_range = distance >= spec[3] and distance <= spec[4]
    is_hit = in_range and attack >= defense
    game.shots += 1

    if not is_hit:
        game.misses += 1
        return "SHOT " + str(attacker_id) + " " + str(target_id) + " " + weapon + " MISS 0 " + str(target.hp) + " " + str(attacker.score)

    game.hits += 1
    mode_bonus = 3 if game.mode == "DUEL" else 0
    damage = spec[1] + old_power // 2 + old_ammo // 4 - distance // 2 - target.power // 6 + mode_bonus
    damage = max(1, damage)
    target.hp -= damage
    killed = target.hp <= 0
    target.hp = max(0, target.hp)
    if killed:
        game.kills += 1
        game.remove(target_id)

    if target.role == "CIVILIAN":
        game.civilian_hits += 1
        attacker.score -= 20 if game.mode == "DUEL" else 30
    elif attacker.role == "COWBOY" and target.role == "OUTLAW":
        attacker.score += 25 if killed else 5
    elif attacker.role == "OUTLAW" and target.role == "COWBOY":
        attacker.score += 20 if killed else 4
    elif attacker.role == "COWBOY" and target.role == "COWBOY" and killed:
        attacker.score -= 10
    elif attacker.role == "OUTLAW" and target.role == "OUTLAW" and killed:
        attacker.score -= 5

    return "SHOT " + str(attacker_id) + " " + str(target_id) + " " + weapon + " HIT " + str(damage) + " " + str(target.hp) + " " + str(attacker.score)
