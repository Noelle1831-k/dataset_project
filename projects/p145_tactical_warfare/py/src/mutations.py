"""State transitions: recruit, move, act, with invariant checks."""

from parser import parse_uint, parse_side, parse_kind, valid_id, chebyshev
from store import Unit, INF, CAV, ART, MAX_CAP


def terrain_bonus(x, y):
    if (x + y) % 3 == 0:
        return 2
    if (x * 7 + y * 5) % 5 == 0:
        return 1
    return 0


def recruit(bf, args):
    if len(args) != 8:
        return "ERR ARGS", None
    uid = args[0]
    if not valid_id(uid):
        return "ERR ARGS", None
    side = parse_side(args[1])
    if side is None or side < 0:
        return "ERR SIDE", None
    kind = parse_kind(args[2])
    if kind is None or kind < 0:
        return "ERR KIND", None
    x = parse_uint(args[3])
    y = parse_uint(args[4])
    if x is None or y is None or x >= bf.width or y >= bf.height:
        return "ERR BOUNDS", None
    hp = parse_uint(args[5])
    atk = parse_uint(args[6])
    mov = parse_uint(args[7])
    if hp is None or atk is None or mov is None:
        return "ERR ARGS", None
    if hp < 1 or hp > 1000 or atk > 200 or mov > 9:
        return "ERR RANGE", None
    if uid in bf.units:
        return "ERR DUP_ID", None
    if bf.size() >= bf.capacity:
        return "ERR CAPACITY", None
    if bf.occupants(x, y) is not None:
        return "ERR OCCUPIED", None
    unit = Unit(uid, side, kind, x, y, hp, atk, mov)
    bf.add(unit)
    return "OK %s" % uid, ("recruit", unit.snapshot())


def move(bf, args):
    if len(args) != 3:
        return "ERR ARGS", None
    uid = args[0]
    x = parse_uint(args[1])
    y = parse_uint(args[2])
    if x is None or y is None:
        return "ERR ARGS", None
    unit = bf.get(uid)
    if unit is None:
        return "ERR NO_UNIT", None
    if x >= bf.width or y >= bf.height:
        return "ERR BOUNDS", None
    dist = chebyshev(unit.x, unit.y, x, y)
    if dist > unit.mov:
        return "ERR NO_MP", None
    other = bf.occupants(x, y)
    if other is not None and other.uid != uid:
        return "ERR OCCUPIED", None
    prev = (unit.x, unit.y, unit.active)
    unit.x = x
    unit.y = y
    unit.active = 0
    return "OK %s" % uid, ("move", unit.uid, prev[0], prev[1], prev[2])


def act(bf, args):
    if len(args) != 2:
        return "ERR ARGS", None
    uid = args[0]
    tuid = args[1]
    unit = bf.get(uid)
    target = bf.get(tuid)
    if unit is None or target is None:
        return "ERR NO_UNIT", None
    if unit.side == target.side:
        return "ERR SAME_SIDE", None
    reach = 1 + (2 if unit.kind == ART else 0)
    dist = chebyshev(unit.x, unit.y, target.x, target.y)
    if dist > reach:
        return "ERR DISTANCE", None
    damage = unit.atk + (2 if unit.kind == CAV else 0)
    damage += terrain_bonus(unit.x, unit.y)
    snapshot = target.snapshot()
    attacker_active = unit.active
    target.hp -= damage
    unit.active = 1
    killed = False
    if target.hp <= 0:
        bf.remove(target.uid)
        bf.kills += 1
        killed = True
    bf.tick += 1
    return "OK %d" % bf.tick, ("act", uid, snapshot, killed, attacker_active)
