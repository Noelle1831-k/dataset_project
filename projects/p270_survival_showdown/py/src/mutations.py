"""State transitions: initialization, spawning, attacks and tick simulation."""

from parser import CmdError, parse_id, parse_int, parse_kind, require_arity
from store import AMMO_CAP, MAX_ENEMIES, Enemy

WEAPONS = {
    "PISTOL": (7, 1, 4),
    "RIFLE": (16, 2, 9),
    "CANNON": (34, 4, 14),
}


def guard_init(state):
    if not state.initialized:
        raise CmdError("NO_INIT")


def guard_alive(state):
    guard_init(state)
    if not state.alive:
        raise CmdError("DEAD")


def cmd_init(state, args):
    require_arity(args, 4)
    radius = parse_int(args[0], 1, 100000)
    interval = parse_int(args[1], 1, 1000)
    amount = parse_int(args[2], 1, 1000)
    player_hp = parse_int(args[3], 1, 100000)
    state.reset(radius, interval, amount, player_hp)
    return ["OK INIT radius=%d" % radius]


def cmd_spawn(state, args):
    guard_alive(state)
    require_arity(args, 6)
    eid = parse_id(args[0])
    kind = parse_kind(args[1])
    hp = parse_int(args[2], 1, 10000)
    bounty = parse_int(args[3], 0, 100000)
    dist = parse_int(args[4], 1, 100000)
    speed = parse_int(args[5], 1, 10)
    if state.find(eid) is not None:
        raise CmdError("DUP_ID")
    if state.count() >= MAX_ENEMIES:
        raise CmdError("CAP")
    if dist > state.arena:
        raise CmdError("RANGE")
    state.add(Enemy(eid, kind, hp, bounty, dist, speed))
    return ["OK SPAWN %s" % eid]


def cmd_attack(state, args):
    guard_alive(state)
    require_arity(args, 2)
    eid = parse_id(args[0])
    name = args[1]
    if name not in WEAPONS:
        raise CmdError("WEAPON")
    target = state.find(eid)
    if target is None:
        raise CmdError("NO_TARGET")
    dmg, cost, reach = WEAPONS[name]
    if state.ammo < cost:
        raise CmdError("AMMO")
    if target.dist > reach:
        raise CmdError("OUT_OF_RANGE")
    state.ammo -= cost
    state.shots += 1
    state.hits += 1
    dmg += state.combo * 2
    target.hp -= dmg
    if target.hp > 0:
        state.combo = 0
        return ["HIT %s hp=%d combo=%d" % (eid, target.hp, state.combo)]
    bonus = target.bounty * (10 + state.combo) // 10
    state.score += bonus
    state.kills += 1
    state.combo += 1
    if state.combo > 10:
        state.combo = 10
    if state.combo > state.best_combo:
        state.best_combo = state.combo
    state.drop(eid)
    return ["KILL %s score=%d combo=%d" % (eid, state.score, state.combo)]


def cmd_tick(state, args):
    guard_alive(state)
    require_arity(args, 1)
    n = parse_int(args[0], 1, 1000, "TICK")
    swept = 0
    for _ in range(n):
        state.tick += 1
        state.ammo = min(AMMO_CAP, state.ammo + 3)
        for enemy in state.enemies:
            moved = enemy.dist - enemy.speed
            enemy.dist = moved if moved > 0 else 0
        for enemy in sorted(state.enemies, key=lambda unit: unit.eid):
            if enemy.dist == 0:
                state.hp -= enemy.bite()
        if state.hp <= 0:
            state.hp = 0
            state.alive = False
            return ["DIED tick=%d score=%d kills=%d" % (state.tick, state.score, state.kills)]
        if state.tick % state.shrink_interval == 0:
            state.arena -= state.shrink_amount
            if state.arena < 1:
                state.arena = 1
            kept = []
            for enemy in state.enemies:
                if enemy.dist > state.arena:
                    swept += 1
                else:
                    kept.append(enemy)
            state.enemies = kept
    return [
        "TICK tick=%d arena=%d hp=%d ammo=%d swept=%d score=%d"
        % (state.tick, state.arena, state.hp, state.ammo, swept, state.score)
    ]


def is_mutating(verb):
    return verb in ("SPAWN", "ATTACK", "TICK")
