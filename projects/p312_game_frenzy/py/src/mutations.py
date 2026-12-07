"""State transitions for init, add, act, step and weapon unlocks."""

import history
from parser import in_range, valid_id
from store import Fighter, WEAPONS


def compute_damage(attacker, target, weapon):
    mult, cost, _unlock = WEAPONS[weapon]
    raw = attacker.atk * mult // 10000
    dmg = raw - target.defense
    if dmg < 1:
        dmg = 1
    return dmg, cost


def apply_hit(attacker, target, dmg):
    before = target.hp
    target.hp = before - dmg
    if target.hp < 0:
        target.hp = 0
    applied = before - target.hp
    gain = applied * 10
    killed = False
    if target.hp == 0 and target.alive:
        target.alive = False
        attacker.kills += 1
        gain += 500
        killed = True
    attacker.score += gain
    return applied, gain, killed


def cmd_init(world, seed, count):
    if not in_range(seed, 0, 1000000000) or not in_range(count, 1, 64):
        return "ERR RANGE"
    state = seed
    world.clear()
    world.add(Fighter("p1", 120, 18, 4))
    index = 1
    while index <= count:
        state = (state * 1103 + 12345) % 1000003
        hp = 40 + state % 41
        state = (state * 1103 + 12345) % 1000003
        atk = 8 + state % 10
        state = (state * 1103 + 12345) % 1000003
        defense = state % 5
        world.add(Fighter("e%d" % index, hp, atk, defense))
        index += 1
    return "OK INIT %d" % count


def cmd_add(world, fid, hp, atk, defense):
    if not valid_id(fid):
        return "ERR ID"
    if not in_range(hp, 1, 100000) or not in_range(atk, 1, 100000):
        return "ERR RANGE"
    if not in_range(defense, 0, 100000):
        return "ERR RANGE"
    if world.find(fid) is not None:
        return "ERR ID"
    if len(world.fighters) >= 128:
        return "ERR FULL"
    history.push(world)
    world.add(Fighter(fid, hp, atk, defense))
    return "OK ADD %s" % fid


def cmd_act(world, attacker_id, target_id, weapon):
    if weapon not in WEAPONS:
        return "ERR WEAPON"
    attacker = world.find(attacker_id)
    target = world.find(target_id)
    if attacker is None or target is None:
        return "ERR ID"
    if attacker_id == target_id:
        return "ERR SAME"
    if not attacker.alive or not target.alive:
        return "ERR DEAD"
    dmg, cost = compute_damage(attacker, target, weapon)
    if attacker.energy < cost:
        return "ERR ENERGY"
    history.push(world)
    attacker.energy -= cost
    applied, gain, killed = apply_hit(attacker, target, dmg)
    if killed and attacker.fid == "p1":
        world.points += 12
    return "OK ACT %d %d %d" % (applied, target.hp, gain)


def cmd_step(world, ticks):
    if not in_range(ticks, 1, 200):
        return "ERR RANGE"
    history.push(world)
    player = world.find("p1")
    tick = 0
    while tick < ticks:
        for fighter in world.fighters:
            if fighter.alive:
                fighter.energy += 15
                if fighter.energy > 100:
                    fighter.energy = 100
        if player is None or not player.alive:
            tick += 1
            continue
        for fighter in world.fighters:
            if fighter.fid == "p1" or not fighter.alive:
                continue
            if fighter.energy < 10:
                continue
            fighter.energy -= 10
            dmg = fighter.atk - player.defense
            if dmg < 1:
                dmg = 1
            applied, gain, killed = apply_hit(fighter, player, dmg)
            if killed:
                break
        tick += 1
    hp = player.hp if player is not None else 0
    return "OK STEP %d %d" % (ticks, hp)


def cmd_unlock(world, weapon):
    if weapon not in WEAPONS:
        return "ERR WEAPON"
    if world.owns(weapon):
        return "ERR OWNED"
    cost = WEAPONS[weapon][2]
    if world.points < cost:
        return "ERR POINTS"
    history.push(world)
    world.points -= cost
    world.unlocked.append(weapon)
    return "OK UNLOCK %s %d" % (weapon, world.points)
