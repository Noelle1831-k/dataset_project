"""Deterministic multi-key ranking with identifier tie-breaking."""

import parser


def metric_value(creature, metric):
    if metric == 0:
        return creature.power
    if metric == 1:
        return creature.agility
    if metric == 2:
        return creature.charm
    if metric == 3:
        return creature.cost
    return creature.total


def cmd_top(world, toks):
    if len(toks) != 3:
        return ["ERR ARGS"]
    k = parser.parse_uint(toks[1])
    if k is None:
        return ["ERR INT"]
    if not parser.in_range(k, 1, 1000):
        return ["ERR RANGE"]
    metric = parser.metric_index(toks[2])
    if metric < 0:
        return ["ERR DOMAIN"]
    rows = []
    for creature in world.all_creatures():
        rows.append((creature, metric_value(creature, metric)))
    rows.sort(key=lambda row: (-row[1], row[0].cid))
    if len(rows) > k:
        rows = rows[:k]
    lines = ["TOP %d" % len(rows)]
    for creature, value in rows:
        lines.append("%s %d %s" % (creature.cid, value, creature.name))
    return lines
