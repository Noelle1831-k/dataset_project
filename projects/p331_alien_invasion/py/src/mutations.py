"""State transitions for initialization, deployment, firing and advances."""

from parser import parse_int, parse_power, valid_id
from store import Alien, active_count


def initialize(game, tokens):
    if len(tokens) != 4:
        return "ERR ARG"
    energy = parse_int(tokens[1], 0, 10000)
    ammo = parse_int(tokens[2], 0, 10000)
    capacity = parse_int(tokens[3], 1, 50)
    if energy is None or ammo is None or capacity is None:
        return "ERR ARG"
    game.reset(energy, ammo, capacity)
    return "OK INIT base=100 energy=%d ammo=%d capacity=%d" % (
        energy, ammo, capacity)


def deploy(game, tokens):
    if len(tokens) != 6:
        return "ERR ARG"
    ident = tokens[1]
    if not valid_id(ident):
        return "ERR ID"
    lane = parse_int(tokens[2], 0, 7)
    distance = parse_int(tokens[3], 1, 100)
    hp = parse_int(tokens[4], 1, 500)
    threat = parse_int(tokens[5], 1, 100)
    if lane is None or distance is None or hp is None or threat is None:
        return "ERR ARG"
    if game.over:
        return "ERR OVER"
    if active_count(game) >= game.capacity:
        return "ERR CAP"
    if game.find(ident) is not None:
        return "ERR DUP"
    speed = 1 + threat // 20
    if speed > 5:
        speed = 5
    game.add(Alien(ident, lane, distance, hp, threat, speed))
    return "OK DEPLOY %s %d" % (ident, active_count(game))


def fire(game, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    ident = tokens[1]
    if not valid_id(ident):
        return "ERR ID"
    power = parse_power(tokens[2])
    if power is None:
        return "ERR ARG"
    if game.over:
        return "ERR OVER"
    alien = game.find(ident)
    if alien is None:
        return "ERR NOID"
    if game.ammo <= 0:
        return "ERR AMMO"
    if game.energy < power:
        return "ERR ENERGY"
    game.ammo -= 1
    game.energy -= power
    if power >= alien.hp:
        gain = alien.threat * 10 + (100 - alien.distance)
        game.score += gain
        game.kills += 1
        game.remove(ident)
        return "OK FIRE %s KILL %d" % (ident, gain)
    alien.hp -= power
    return "OK FIRE %s HIT %d" % (ident, alien.hp)


def advance(game, tokens):
    if len(tokens) != 2:
        return "ERR ARG"
    ticks = parse_int(tokens[1], 1, 10)
    if ticks is None:
        return "ERR ARG"
    if game.over:
        return "ERR OVER"
    breaches_now = 0
    tick = 0
    while tick < ticks:
        tick += 1
        index = 0
        while index < len(game.aliens):
            alien = game.aliens[index]
            alien.distance -= alien.speed
            if alien.distance <= 0:
                game.base -= alien.threat
                if game.base < 0:
                    game.base = 0
                game.breaches += 1
                breaches_now += 1
                del game.aliens[index]
            else:
                index += 1
        if game.base == 0:
            game.over = True
            break
    return "OK ADVANCE breaches=%d active=%d base=%d" % (
        breaches_now, active_count(game), game.base)
