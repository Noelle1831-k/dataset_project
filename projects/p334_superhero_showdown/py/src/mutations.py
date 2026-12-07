from parser import parse_bounded, valid_token
from store import Hero


def _range_error(value, low, high):
    if value < low or value > high:
        return True
    return False


def add_hero(store, history, tokens):
    if len(tokens) != 5:
        return "ERR ARG"
    hero_id = tokens[1]
    name = tokens[2]
    if not valid_token(hero_id) or not valid_token(name):
        return "ERR ARG"
    power, code = parse_bounded(tokens[3], 0, 9999)
    if code:
        return "ERR " + code
    energy, code = parse_bounded(tokens[4], 0, 999)
    if code:
        return "ERR " + code
    if store.get(hero_id) is not None:
        return "ERR DUP"
    if store.count() >= 256:
        return "ERR FULL"
    history.record(store)
    store.add(Hero(hero_id, name, power, energy))
    return "OK ADD " + hero_id


def _training_values(hero, tokens):
    if len(tokens) != 4:
        return None, "ERR ARG"
    if not valid_token(tokens[1]):
        return None, "ERR ARG"
    dp, code = parse_bounded(tokens[2], -999, 999)
    if code:
        return None, "ERR " + code
    de, code = parse_bounded(tokens[3], -999, 999)
    if code:
        return None, "ERR " + code
    new_power = hero.power + dp
    new_energy = hero.energy + de
    if _range_error(new_power, 0, 9999) or _range_error(new_energy, 0, 999):
        return None, "ERR RANGE"
    return (new_power, new_energy), None


def train_hero(store, history, tokens):
    if len(tokens) < 2 or not valid_token(tokens[1]):
        return "ERR ARG"
    hero = store.get(tokens[1])
    if hero is None:
        return "ERR NO_HERO"
    if not hero.active:
        return "ERR INACTIVE"
    values, code = _training_values(hero, tokens)
    if code:
        return code
    history.record(store)
    hero.power = values[0]
    hero.energy = values[1]
    return "OK TRAIN %s %d %d" % (hero.id, hero.power, hero.energy)


def _combo_count(energy):
    combo = 0
    remaining = energy
    while combo < 5 and remaining >= 10:
        combo += 1
        remaining -= 10
    return combo


def _knockout(hero):
    if hero.losses >= 3 and hero.active:
        hero.active = False
        return " KO " + hero.id
    return ""


def fight(store, history, tokens):
    if len(tokens) != 3:
        return "ERR ARG"
    attacker = store.get(tokens[1]) if valid_token(tokens[1]) else None
    defender = store.get(tokens[2]) if valid_token(tokens[2]) else None
    if attacker is None or defender is None:
        return "ERR NO_HERO"
    if attacker.id == defender.id:
        return "ERR SAME_HERO"
    if not attacker.active or not defender.active:
        return "ERR INACTIVE"
    if attacker.energy <= 0 or defender.energy <= 0:
        return "ERR EXHAUSTED"
    combo = _combo_count(attacker.energy)
    strike = attacker.power * 10 + attacker.energy * 3 + combo * 40 + attacker.streak * 30
    guard = defender.power * 8 + defender.energy * 2 + 120
    history.record(store)
    if strike > guard:
        margin = strike - guard
        damage = margin // 10 + combo * 5 + 1
        attacker.wins += 1
        attacker.streak += 1
        attacker.score += damage + attacker.streak * 2
        attacker.energy -= min(attacker.energy, 10 + combo * 2)
        defender.losses += 1
        defender.streak = 0
        defender.energy -= min(defender.energy, damage // 2)
        winner = attacker
    else:
        margin = guard - strike
        damage = margin // 10 + combo * 3 + 1
        defender.wins += 1
        defender.streak += 1
        defender.score += damage + defender.streak * 2
        defender.energy -= min(defender.energy, 8 + combo * 2)
        attacker.losses += 1
        attacker.streak = 0
        attacker.energy -= min(attacker.energy, damage // 3)
        winner = defender
    suffix = _knockout(defender) if winner is attacker else _knockout(attacker)
    return "OK FIGHT %s %d %d %d%s" % (
        winner.id, damage, attacker.energy, defender.energy, suffix)
