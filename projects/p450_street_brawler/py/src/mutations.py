"""Create/update state transitions: spawn, strike, guard, special."""

from store import add_entity, find_entity
import history

ENERGY_CAP = 120
SPECIAL_COSTS = {"flurry": 20, "heavy": 30, "sweep": 15}


def spawn(world, ident, name, hp, atk, tier):
    if find_entity(world, ident) is not None:
        return "DUPLICATE", None
    slot = add_entity(world, ident, name, hp, atk, tier)
    if slot is None:
        return "STATE", None
    history.record(world, 0, slot.slot)
    return None, "OK %s %d" % (ident, hp)


def apply_damage(world, entity, damage, combo_bonus):
    entity.hp = entity.hp - damage
    if entity.hp < 0:
        entity.hp = 0
    world.damage += damage
    world.hits += 1
    flag = 0
    if entity.hp == 0 and entity.alive:
        entity.alive = False
        world.defeated += 1
        flag = 1
        reward = 50 + 3 * entity.atk + 20 * entity.tier + 10 * world.level + 5 * combo_bonus
        world.score += reward
    return flag


def strike(world, ident, combo):
    entity = find_entity(world, ident)
    if entity is None or not entity.alive:
        return "NOTFOUND", None
    history.record(world, 1, entity.slot)
    base = 4 + 3 * combo + 2 * world.level - 2 * entity.tier
    if base < 1:
        base = 1
    if entity.guard > 0:
        damage = base // 2
        entity.guard = entity.guard - 2 * combo
        if entity.guard < 0:
            entity.guard = 0
    else:
        damage = base
    world.energy += 3
    if world.energy > ENERGY_CAP:
        world.energy = ENERGY_CAP
    flag = apply_damage(world, entity, damage, combo)
    line = "HIT %s %d %d %d" % (ident, damage, entity.hp, flag)
    return None, line


def guard(world, ident, shield):
    entity = find_entity(world, ident)
    if entity is None or not entity.alive:
        return "NOTFOUND", None
    history.record(world, 2, entity.slot)
    entity.guard = shield
    return None, "OK %s %d" % (ident, shield)


def special(world, ident, kind):
    entity = find_entity(world, ident)
    if entity is None or not entity.alive:
        return "NOTFOUND", None
    cost = SPECIAL_COSTS[kind]
    if world.energy < cost:
        return "STATE", None
    history.record(world, 3, entity.slot)
    world.energy -= cost
    if kind == "flurry":
        damage = 3 * (3 + world.level)
    elif kind == "heavy":
        damage = 20 + 4 * world.level - 2 * entity.tier
        if entity.guard > 0:
            damage = damage // 2
    else:
        if entity.guard > 0:
            damage = 6 + 2 * world.level + 2 * entity.guard
            entity.guard = 0
        else:
            damage = 6 + 2 * world.level
    flag = apply_damage(world, entity, damage, 0)
    line = "SP %s %s %d %d %d %d" % (kind, ident, damage, entity.hp, world.energy, flag)
    return None, line
