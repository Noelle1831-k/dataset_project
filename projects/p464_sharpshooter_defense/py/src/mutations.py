"""State transitions: initialization, deployment, upgrades and tick combat."""

from parser import RIFLES, MAX_ENEMIES, MAX_LEVEL, find_rifle, in_bounds, parse_int, valid_id
from store import Unit, Enemy
from ranking import select_target


def cmd_init(state, args):
    if len(args) != 4:
        return ["ERR SYNTAX"]
    w = parse_int(args[0])
    h = parse_int(args[1])
    hp = parse_int(args[2])
    credits = parse_int(args[3])
    if w is None or h is None or hp is None or credits is None:
        return ["ERR ARG"]
    if w < 1 or w > 40 or h < 1 or h > 40:
        return ["ERR BOUNDS"]
    if hp < 1 or hp > 100000 or credits < 0 or credits > 1000000:
        return ["ERR ARG"]
    state.reset(w, h, hp, credits)
    return ["OK INIT W=%d H=%d BASE=%d CREDITS=%d" % (w, h, hp, credits)]


def cmd_deploy(state, args):
    if not state.inited:
        return ["ERR NO_INIT"]
    if len(args) != 4:
        return ["ERR SYNTAX"]
    uid = args[0]
    x = parse_int(args[1])
    y = parse_int(args[2])
    if not valid_id(uid) or x is None or y is None:
        return ["ERR ARG"]
    idx = find_rifle(args[3])
    if idx < 0:
        return ["ERR RIFLE"]
    if not in_bounds(state, x, y):
        return ["ERR BOUNDS"]
    if state.find_unit(uid) is not None:
        return ["ERR DUP_ID"]
    if state.tile_taken(x, y):
        return ["ERR OCCUPIED"]
    if state.at_capacity():
        return ["ERR CAPACITY"]
    rifle = RIFLES[idx]
    if state.credits < rifle["cost"]:
        return ["ERR CREDITS"]
    state.credits -= rifle["cost"]
    unit = Unit(uid, x, y, idx, len(state.units) + 1)
    unit.power = rifle["power"]
    unit.reach = rifle["range"]
    unit.acc = rifle["acc"]
    state.units.append(unit)
    line = "OK DEPLOY %s RIFLE=%s POWER=%d RANGE=%d CREDITS=%d" % (
        uid, rifle["name"], unit.power, unit.reach, state.credits)
    return [line]


def cmd_upgrade(state, args):
    if not state.inited:
        return ["ERR NO_INIT"]
    if len(args) != 1:
        return ["ERR SYNTAX"]
    unit = state.find_unit(args[0])
    if unit is None:
        return ["ERR NO_UNIT"]
    if unit.level >= MAX_LEVEL:
        return ["ERR MAX_LEVEL"]
    cost = 50 + 40 * unit.level
    if state.credits < cost:
        return ["ERR CREDITS"]
    state.credits -= cost
    unit.level += 1
    unit.power += 1
    line = "OK UPGRADE %s POWER=%d LEVEL=%d CREDITS=%d" % (
        unit.id, unit.power, unit.level, state.credits)
    return [line]


def cmd_retire(state, args):
    if not state.inited:
        return ["ERR NO_INIT"]
    if len(args) != 1:
        return ["ERR SYNTAX"]
    unit = state.find_unit(args[0])
    if unit is None:
        return ["ERR NO_UNIT"]
    state.units = [u for u in state.units if u.id != unit.id]
    return ["OK RETIRE %s UNITS=%d CREDITS=%d" % (unit.id, len(state.units), state.credits)]


def spawn_enemy(state):
    """Place one wave enemy on a border tile using a closed-form pattern."""
    if len(state.enemies) >= MAX_ENEMIES:
        return
    s = state.spawn_index
    state.spawn_index = s + 1
    side = s % 4
    if side == 0:
        x = state.w - 1
        y = (s * 7 + 3) % state.h
    elif side == 1:
        x = (s * 5 + 1) % state.w
        y = state.h - 1
    elif side == 2:
        x = 0
        y = (s * 7 + 3) % state.h
    else:
        x = (s * 5 + 1) % state.w
        y = 0
    hp = 1 + s // 10
    if hp > 6:
        hp = 6
    enemy = Enemy(state.next_enemy, x, y, hp)
    state.next_enemy += 1
    state.enemies.append(enemy)


def resolve_fire(state):
    """Every unit fires once at its nearest living target."""
    total_kills = 0
    for unit in state.units:
        target = select_target(state, unit)
        if target is None:
            continue
        unit.shots += 1
        state.shots += 1
        roll = (state.tick * 37 + unit.seed * 101 + target.id * 13 + unit.shots * 7) % 10000
        if roll < unit.acc:
            unit.hits += 1
            state.hits += 1
            target.hp -= unit.power
            if target.hp <= 0:
                unit.kills += 1
                state.kills += 1
                total_kills += 1
                state.credits += 5 + target.max_hp * 2
                state.enemies = [e for e in state.enemies if e.id != target.id]
    return total_kills


def advance_enemies(state):
    """Move enemies one tile toward the base and register breaches."""
    leaks = 0
    remain = []
    for enemy in state.enemies:
        if enemy.x > 0:
            enemy.x -= 1
        elif enemy.y > 0:
            enemy.y -= 1
        if enemy.x == 0 and enemy.y == 0:
            leaks += 1
            state.base_hp -= enemy.hp
            if state.base_hp < 0:
                state.base_hp = 0
        else:
            remain.append(enemy)
    state.enemies = remain
    state.leaks += leaks
    return leaks


def cmd_step(state, args):
    if not state.inited:
        return ["ERR NO_INIT"]
    if len(args) != 1:
        return ["ERR SYNTAX"]
    n = parse_int(args[0])
    if n is None:
        return ["ERR ARG"]
    if n < 1 or n > 50:
        return ["ERR ARG"]
    if state.base_hp <= 0:
        return ["ERR BASE_DESTROYED"]
    kills = 0
    leaks = 0
    for _ in range(n):
        state.tick += 1
        spawn_enemy(state)
        kills += resolve_fire(state)
        leaks += advance_enemies(state)
        if state.base_hp <= 0:
            break
    line = "OK STEP TICK=%d KILLS=%d LEAKS=%d BASE=%d CREDITS=%d ALIVE=%d" % (
        state.tick, kills, leaks, state.base_hp, state.credits, len(state.enemies))
    return [line]
