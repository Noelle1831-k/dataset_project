"""Roster create, upgrade and dogfight mutation commands."""

from parser import parse_int, parse_word, valid_class, valid_stat_field, MAX_STAT
from store import Plane, MAX_STAT

ADD_COST_LIMIT = 100000
UPGRADE_UNIT_COST = 12
MISSION_ROUND_LIMIT = 24


def resolve_dogfight(plane, enemy_hp, enemy_atk, enemy_def):
    """Run the deterministic attacker-first duel and report the outcome."""
    plane_hp = 100 + plane.defense
    hp_left = enemy_hp
    rounds = 0
    while rounds < MISSION_ROUND_LIMIT and hp_left > 0 and plane_hp > 0:
        rounds += 1
        hp_left -= max(1, plane.atk * 2 - enemy_def)
        if hp_left <= 0:
            break
        plane_hp -= max(1, enemy_atk - plane.defense // 2)
    damage = 100 + plane.defense - plane_hp
    if damage < 0:
        damage = 0
    win = hp_left <= 0
    return (win, rounds, damage)


def cmd_add(sq, args, hist):
    """ADD <id> <class> <atk> <def> <speed> <cost>."""
    if not sq.active:
        return "ERR NO_INIT"
    if len(args) != 7:
        return "ERR ARG"
    pid = parse_word(args[1], 16)
    cls = valid_class(args[2])
    atk = parse_int(args[3], 0, MAX_STAT)
    dfn = parse_int(args[4], 0, MAX_STAT)
    spd = parse_int(args[5], 0, MAX_STAT)
    cost = parse_int(args[6], 1, ADD_COST_LIMIT)
    if pid is None or cls is None:
        return "ERR ARG"
    if atk is None or dfn is None or spd is None or cost is None:
        return "ERR ARG"
    if sq.find(pid) is not None:
        return "ERR DUP_ID"
    if cost > sq.credits:
        return "ERR CREDITS"
    hist.push(sq)
    sq.credits -= cost
    sq.turn += 1
    sq.insert(Plane(pid, cls, atk, dfn, spd, cost))
    return "OK ADD %s %d" % (pid, sq.credits)


def cmd_upgrade(sq, args, hist):
    """UPGRADE <id> <atk|def|speed> <amount>."""
    if not sq.active:
        return "ERR NO_INIT"
    if len(args) != 4:
        return "ERR ARG"
    pid = parse_word(args[1], 16)
    field = valid_stat_field(args[2])
    amount = parse_int(args[3], 1, 20)
    if pid is None or field is None or amount is None:
        return "ERR ARG"
    plane = sq.find(pid)
    if plane is None:
        return "ERR NO_ID"
    current = plane.field_value(field)
    if current + amount > MAX_STAT:
        return "ERR LIMIT"
    price = amount * UPGRADE_UNIT_COST
    if price > sq.credits:
        return "ERR CREDITS"
    hist.push(sq)
    plane.set_field(field, current + amount)
    sq.credits -= price
    sq.turn += 1
    return "OK UPGRADE %s %s %d %d" % (pid, field, current + amount, sq.credits)


def cmd_mission(sq, args, hist):
    """MISSION <id> <enemy_hp> <enemy_atk> <enemy_def>."""
    if not sq.active:
        return "ERR NO_INIT"
    if len(args) != 5:
        return "ERR ARG"
    pid = parse_word(args[1], 16)
    enemy_hp = parse_int(args[2], 1, 1000)
    enemy_atk = parse_int(args[3], 0, 100)
    enemy_def = parse_int(args[4], 0, 100)
    if pid is None or enemy_hp is None:
        return "ERR ARG"
    if enemy_atk is None or enemy_def is None:
        return "ERR ARG"
    plane = sq.find(pid)
    if plane is None:
        return "ERR NO_ID"
    fuel_cost = 12 + enemy_hp // 10
    if sq.fuel < fuel_cost:
        return "ERR FUEL"
    hist.push(sq)
    sq.fuel -= fuel_cost
    sq.turn += 1
    plane.missions += 1
    win, rounds, damage = resolve_dogfight(plane, enemy_hp, enemy_atk, enemy_def)
    reward = 0
    if win:
        plane.kills += 1
        reward = 50 + enemy_hp // 2
        sq.credits += reward
    plane.damage += damage
    result = "WIN" if win else "LOSE"
    return "OK MISSION %s %s %d %d %d" % (pid, result, rounds, damage, reward)
