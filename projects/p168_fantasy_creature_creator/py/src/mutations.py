"""State transitions: INIT, ADD, UPDATE and DELETE with invariant checks."""

import analytics
import history
import parser
import store


def cmd_init(world, toks):
    if len(toks) != 3:
        return ["ERR ARGS"]
    capacity = parser.parse_uint(toks[1])
    budget = parser.parse_uint(toks[2])
    if capacity is None or budget is None:
        return ["ERR INT"]
    if not parser.in_range(capacity, 1, 1000):
        return ["ERR RANGE"]
    if not parser.in_range(budget, 0, 100000000):
        return ["ERR RANGE"]
    world.reset(capacity, budget)
    return ["OK INIT %d %d" % (capacity, budget)]


def cmd_add(world, toks):
    if len(toks) != 9:
        return ["ERR ARGS"]
    cid = toks[1]
    if not parser.valid_id(cid):
        return ["ERR DOMAIN"]
    name = toks[2]
    if not parser.valid_name(name):
        return ["ERR DOMAIN"]
    parts = []
    for idx in range(4):
        part_name, quality, code = parser.parse_part_checked(toks[3 + idx])
        if code is not None:
            return ["ERR " + code]
        parts.append([part_name, quality])
    ci = parser.color_index(toks[7])
    if ci < 0:
        return ["ERR DOMAIN"]
    pi = parser.pattern_index(toks[8])
    if pi < 0:
        return ["ERR DOMAIN"]
    if world.find(cid) is not None:
        return ["ERR DUP"]
    if world.is_full():
        return ["ERR FULL"]
    creature = store.Creature(cid, name, parts, ci, pi)
    analytics.derive(creature)
    if world.total_cost + creature.cost > world.budget:
        return ["ERR BUDGET"]
    world.insert(creature)
    history.push(world, ("add", cid))
    return ["OK ADD %s %d" % (cid, creature.cost)]


def cmd_update(world, toks):
    if len(toks) != 4:
        return ["ERR ARGS"]
    slot = parser.slot_index(toks[2])
    if slot < 0:
        return ["ERR DOMAIN"]
    quality = parser.parse_uint(toks[3])
    if quality is None:
        return ["ERR INT"]
    if not parser.in_range(quality, 1, 100):
        return ["ERR RANGE"]
    creature = world.find(toks[1])
    if creature is None:
        return ["ERR NOENT"]
    old_cost = creature.cost
    old_quality = creature.parts[slot][1]
    analytics.rewrite_quality(creature, slot, quality)
    delta = creature.cost - old_cost
    if world.total_cost + delta > world.budget:
        analytics.rewrite_quality(creature, slot, old_quality)
        return ["ERR BUDGET"]
    world.total_cost += delta
    history.push(world, ("update", creature.cid, slot, old_quality, old_cost))
    return ["OK UPDATE %s %d %d" % (creature.cid, old_cost, creature.cost)]


def cmd_delete(world, toks):
    if len(toks) != 2:
        return ["ERR ARGS"]
    cid = toks[1]
    if not parser.valid_id(cid):
        return ["ERR DOMAIN"]
    creature = world.find(cid)
    if creature is None:
        return ["ERR NOENT"]
    world.remove(cid)
    history.push(world, ("delete", creature))
    return ["OK DELETE %s %d" % (cid, creature.cost)]
