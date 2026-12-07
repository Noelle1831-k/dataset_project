"""Undo stack recording successful mutations and replaying inverses."""

import analytics
import parser


def push(world, entry):
    world.history.append(entry)


def undo_one(world):
    if not world.history:
        return False
    entry = world.history.pop()
    kind = entry[0]
    if kind == "add":
        world.remove(entry[1])
        return True
    if kind == "update":
        _, cid, slot, old_quality, old_cost = entry
        creature = world.find(cid)
        if creature is not None:
            current = creature.cost
            analytics.rewrite_quality(creature, slot, old_quality)
            world.total_cost += creature.cost - current
        return True
    if kind == "delete":
        world.insert(entry[1])
        return True
    return False


def cmd_undo(world, toks):
    if len(toks) != 2:
        return ["ERR ARGS"]
    n = parser.parse_uint(toks[1])
    if n is None:
        return ["ERR INT"]
    if n > 1000:
        return ["ERR RANGE"]
    applied = 0
    while applied < n:
        if not undo_one(world):
            break
        applied += 1
    return ["OK UNDO %d" % applied]
