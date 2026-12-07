"""Undo journal: snapshot before every mutation and replay inversely."""

JOURNAL_LIMIT = 1024


def record(world, kind, slot):
    if len(world.journal) >= JOURNAL_LIMIT:
        world.journal.pop(0)
    entity = None
    if slot >= 0 and slot < len(world.entities):
        entity = world.entities[slot]
    entry = {
        "kind": kind,
        "slot": slot,
        "hp": entity.hp if entity is not None else 0,
        "guard": entity.guard if entity is not None else 0,
        "alive": entity.alive if entity is not None else 0,
        "used": entity.used if entity is not None else 0,
        "score": world.score,
        "energy": world.energy,
        "damage": world.damage,
        "hits": world.hits,
        "defeated": world.defeated,
    }
    world.journal.append(entry)


def restore(world, entry):
    slot = entry["slot"]
    if slot >= 0 and slot < len(world.entities):
        entity = world.entities[slot]
        entity.used = bool(entry["used"])
        entity.alive = bool(entry["alive"])
        entity.hp = entry["hp"]
        entity.guard = entry["guard"]
    world.score = entry["score"]
    world.energy = entry["energy"]
    world.damage = entry["damage"]
    world.hits = entry["hits"]
    world.defeated = entry["defeated"]


def undo(world, count):
    applied = 0
    while applied < count and len(world.journal) > 0:
        entry = world.journal.pop()
        restore(world, entry)
        applied += 1
    return applied


def depth(world):
    return len(world.journal)
