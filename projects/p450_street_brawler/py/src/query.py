"""Filtering, range scans and listing projection."""

from store import alive_entities, find_entity, threat_of


def entity_line(entity):
    alive = 1 if entity.alive else 0
    return "E %s %s %d %d %d %d %d" % (
        entity.ident,
        entity.name,
        entity.hp,
        entity.atk,
        entity.tier,
        entity.guard,
        alive,
    )


def matches(entity, mode, arg):
    if mode == "all":
        return True
    if mode == "alive":
        return entity.alive
    if mode == "tier":
        return entity.tier == arg
    if mode == "hp":
        return entity.hp >= arg
    if mode == "name":
        return entity.name.startswith(arg)
    return False


def select(world, mode, arg):
    chosen = []
    for entity in world.entities:
        if not entity.used:
            continue
        if matches(entity, mode, arg):
            chosen.append(entity)
    chosen.sort(key=lambda item: item.ident)
    return chosen


def run_query(world, mode, arg):
    chosen = select(world, mode, arg)
    lines = ["Q %d" % len(chosen)]
    for entity in chosen:
        lines.append(entity_line(entity))
    return lines
