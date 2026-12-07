"""Range filtering over part qualities and deterministic listing."""

import parser


def cmd_list(world, toks):
    if len(toks) != 4:
        return ["ERR ARGS"]
    slot = parser.slot_index(toks[1])
    if slot < 0:
        return ["ERR DOMAIN"]
    lo = parser.parse_uint(toks[2])
    if lo is None:
        return ["ERR INT"]
    hi = parser.parse_uint(toks[3])
    if hi is None:
        return ["ERR INT"]
    if not parser.in_range(lo, 1, 100) or not parser.in_range(hi, 1, 100):
        return ["ERR RANGE"]
    if lo > hi:
        return ["ERR RANGE"]
    matches = []
    for creature in world.all_creatures():
        quality = creature.parts[slot][1]
        if quality < lo:
            continue
        if quality > hi:
            continue
        matches.append((creature, quality))
    lines = ["LIST %d" % len(matches)]
    for creature, quality in matches:
        lines.append("%s %d %s" % (creature.cid, quality, creature.name))
    return lines
