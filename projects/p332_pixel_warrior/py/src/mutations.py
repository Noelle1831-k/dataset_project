"""Combat state transitions: spawn, strike, upgrade and wave retreat."""

from parser import in_range, one_of, parse_int, valid_id
from store import (Enemy, MAX_ENEMIES, MAX_LEVEL, TYPE_BASE, TYPES, WEAPONS)


def spawn(game, args):
    """Create a new enemy for the current wave."""
    if len(args) != 4:
        return None, "ARG"
    if game.hp <= 0:
        return None, "DEAD"
    eid, etype, hp_text, atk_text = args
    if not valid_id(eid):
        return None, "ARG"
    if not one_of(etype, TYPES):
        return None, "TYPE"
    hp = parse_int(hp_text)
    if hp is None:
        return None, "ARG"
    if not in_range(hp, 1, 10000):
        return None, "RANGE"
    atk = parse_int(atk_text)
    if atk is None:
        return None, "ARG"
    if not in_range(atk, 0, 1000):
        return None, "RANGE"
    if game.find_index(eid) >= 0:
        return None, "ID"
    if len(game.enemies) >= MAX_ENEMIES:
        return None, "FULL"
    game.add(Enemy(eid, etype, hp, atk, game.wave))
    line = "OK SPAWN id=%s wave=%d hp=%d atk=%d" % (eid, game.wave, hp, atk)
    return [line], None


def strike(game, args):
    """Player attack: exact integer damage, bounty on kill, counter hit."""
    if len(args) != 2:
        return None, "ARG"
    if game.hp <= 0:
        return None, "DEAD"
    eid, power_text = args
    if not valid_id(eid):
        return None, "ARG"
    power = parse_int(power_text)
    if power is None:
        return None, "ARG"
    if not in_range(power, 1, 10000):
        return None, "RANGE"
    enemy = game.get(eid)
    if enemy is None:
        return None, "NOTFOUND"
    dmg = power + game.atk
    enemy.hp = enemy.hp - dmg
    killed = 0
    left = enemy.hp
    if enemy.hp <= 0:
        killed = 1
        left = 0
        bounty = TYPE_BASE[enemy.etype] + enemy.max_hp // 5
        game.score = game.score + bounty
        game.coins = game.coins + bounty
        game.remove_at(game.find_index(eid))
    else:
        game.hp = game.hp - enemy.atk
        if game.hp < 0:
            game.hp = 0
    line = "OK STRIKE id=%s dmg=%d left=%d killed=%d hp=%d score=%d coins=%d" % (
        eid, dmg, left, killed, game.hp, game.score, game.coins)
    return [line], None


def upgrade(game, args):
    """Sequential weapon unlocking, paid in coins, each level adds attack."""
    if len(args) != 2:
        return None, "ARG"
    if game.hp <= 0:
        return None, "DEAD"
    weapon, level_text = args
    if not one_of(weapon, WEAPONS):
        return None, "WEAPON"
    level = parse_int(level_text)
    if level is None:
        return None, "ARG"
    if not in_range(level, 1, MAX_LEVEL):
        return None, "RANGE"
    current = game.weapons[weapon]
    if level != current + 1:
        return None, "LEVEL"
    cost = 40 * level
    if game.coins < cost:
        return None, "COINS"
    game.coins = game.coins - cost
    game.weapons[weapon] = level
    game.atk = game.atk + 3
    line = "OK UPGRADE weapon=%s level=%d atk=%d coins=%d" % (
        weapon, level, game.atk, game.coins)
    return [line], None


def wave(game, args):
    """Retreat into the next wave; leftover enemies deal summed counter damage."""
    if len(args) != 0:
        return None, "ARG"
    if game.hp <= 0:
        return None, "DEAD"
    if game.wave >= game.max_waves:
        return None, "MAXWAVE"
    engaged = len(game.enemies)
    dmg = 0
    for enemy in game.enemies:
        dmg = dmg + enemy.atk
    game.hp = game.hp - dmg
    if game.hp < 0:
        game.hp = 0
    game.wave = game.wave + 1
    line = "OK WAVE wave=%d engaged=%d dmg=%d hp=%d score=%d coins=%d" % (
        game.wave, engaged, dmg, game.hp, game.score, game.coins)
    return [line], None
