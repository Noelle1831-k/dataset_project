"""Core world/entity containers and slot based indexing."""

MAX_ENTITIES = 48


class Entity:
    def __init__(self, slot, ident, name, hp, atk, tier):
        self.slot = slot
        self.ident = ident
        self.name = name
        self.max_hp = hp
        self.hp = hp
        self.atk = atk
        self.tier = tier
        self.guard = 0
        self.used = True
        self.alive = True


class World:
    def __init__(self):
        self.initialized = False
        self.level = 0
        self.max_hp = 0
        self.energy = 0
        self.score = 0
        self.damage = 0
        self.hits = 0
        self.defeated = 0
        self.entities = []
        self.journal = []

    def reset(self, level, max_hp, energy):
        self.initialized = True
        self.level = level
        self.max_hp = max_hp
        self.energy = energy
        self.score = 0
        self.damage = 0
        self.hits = 0
        self.defeated = 0
        self.entities = []
        self.journal = []


def new_world():
    return World()


def find_entity(world, ident):
    for entity in world.entities:
        if entity.used and entity.ident == ident:
            return entity
    return None


def free_slot(world):
    for slot in range(MAX_ENTITIES):
        if slot >= len(world.entities):
            return slot
        if not world.entities[slot].used:
            return slot
    return -1


def add_entity(world, ident, name, hp, atk, tier):
    slot = free_slot(world)
    if slot < 0:
        return None
    entity = Entity(slot, ident, name, hp, atk, tier)
    if slot == len(world.entities):
        world.entities.append(entity)
    else:
        world.entities[slot] = entity
    return entity


def alive_entities(world):
    result = []
    for entity in world.entities:
        if entity.used and entity.alive:
            result.append(entity)
    return result


def threat_of(entity):
    return entity.hp + 3 * entity.atk + 15 * entity.tier + 2 * entity.guard
