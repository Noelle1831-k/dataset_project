"""Entity containers and dungeon state initialization."""

MAX_ENTITIES = 128


class Entity:
    """A live-or-defeated dungeon object."""

    __slots__ = ("id", "kind", "x", "y", "hp", "atk", "gold", "alive")

    def __init__(self, entity_id, kind, x, y, hp, atk, gold):
        self.id = entity_id
        self.kind = kind
        self.x = x
        self.y = y
        self.hp = hp
        self.atk = atk
        self.gold = gold
        self.alive = True


class Game:
    """Mutable simulation state plus an undo snapshot stack."""

    __slots__ = (
        "inited", "width", "height", "hero_hp", "hero_max", "hero_atk",
        "pos_x", "pos_y", "gold", "turns", "kills", "entities", "history",
    )

    def __init__(self):
        self.inited = False
        self.width = 0
        self.height = 0
        self.hero_hp = 0
        self.hero_max = 0
        self.hero_atk = 0
        self.pos_x = 0
        self.pos_y = 0
        self.gold = 0
        self.turns = 0
        self.kills = 0
        self.entities = []
        self.history = []


def reset_game(game, width, height, hero_hp, hero_atk):
    """Install a fresh dungeon and discard all previous history."""
    game.inited = True
    game.width = width
    game.height = height
    game.hero_hp = hero_hp
    game.hero_max = hero_hp
    game.hero_atk = hero_atk
    game.pos_x = 0
    game.pos_y = 0
    game.gold = 0
    game.turns = 0
    game.kills = 0
    game.entities = []
    game.history = []


def find_entity(game, entity_id):
    """Find by unique ID, including defeated objects."""
    for entity in game.entities:
        if entity.id == entity_id:
            return entity
    return None


def sorted_entities(game, kind=None, alive_only=True):
    """Return an ID-sorted list, optionally filtered by kind/life state."""
    selected = []
    for entity in game.entities:
        if alive_only and not entity.alive:
            continue
        if kind is not None and entity.kind != kind:
            continue
        selected.append(entity)
    selected.sort(key=lambda item: item.id)
    return selected


def count_alive(game, kind=None):
    """Count living entities of an optional kind."""
    total = 0
    for entity in game.entities:
        if not entity.alive:
            continue
        if kind is not None and entity.kind != kind:
            continue
        total += 1
    return total
