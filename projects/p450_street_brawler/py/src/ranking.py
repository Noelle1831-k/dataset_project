"""Deterministic multi-key threat ranking with id tie-breaking."""

from store import alive_entities, threat_of

MAX_RANK = 48


def order_entities(world):
    chosen = alive_entities(world)
    chosen.sort(key=lambda item: (-threat_of(item), item.ident))
    return chosen


def rank(world, k):
    chosen = order_entities(world)
    count = k
    if count > len(chosen):
        count = len(chosen)
    lines = ["RANK %d" % count]
    for i in range(count):
        entity = chosen[i]
        lines.append("R %d %s %d" % (i + 1, entity.ident, threat_of(entity)))
    return lines


def top_entity(world):
    chosen = order_entities(world)
    if not chosen:
        return None
    return chosen[0]
