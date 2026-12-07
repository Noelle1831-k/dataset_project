"""Territory entities, terrain constants and the fixed world definition."""

OWNER_PLAYER = "PLAYER"
OWNER_ENEMY = "ENEMY"
OWNER_NEUTRAL = "NEUTRAL"
OWNERS = (OWNER_PLAYER, OWNER_ENEMY, OWNER_NEUTRAL)

TERRAINS = {
    "PLAINS": 100,
    "HILLS": 120,
    "FOREST": 110,
    "DESERT": 90,
    "MOUNTAIN": 140,
}

WORLD = (
    ("T1", "Alderan", "PLAINS", OWNER_PLAYER, 12, 2, 5),
    ("T2", "Bastion", "HILLS", OWNER_PLAYER, 8, 1, 4),
    ("T3", "Cinder", "FOREST", OWNER_PLAYER, 6, 0, 3),
    ("T4", "Dune", "DESERT", OWNER_ENEMY, 5, 1, 2),
    ("T5", "Everpeak", "MOUNTAIN", OWNER_ENEMY, 9, 3, 6),
    ("T6", "Frostmoor", "FOREST", OWNER_ENEMY, 4, 0, 3),
    ("T7", "Granite", "HILLS", OWNER_ENEMY, 7, 2, 4),
    ("T8", "Haven", "PLAINS", OWNER_ENEMY, 6, 1, 5),
    ("T9", "Ironhold", "MOUNTAIN", OWNER_ENEMY, 10, 4, 7),
    ("T10", "Juniper", "FOREST", OWNER_NEUTRAL, 3, 0, 3),
    ("T11", "Karst", "DESERT", OWNER_NEUTRAL, 2, 0, 2),
    ("T12", "Lowmoor", "PLAINS", OWNER_NEUTRAL, 4, 1, 4),
)

CAPITAL = "T1"


class Territory:
    """A world-map province with garrison, fortification and resource yield."""

    __slots__ = ("tid", "name", "terrain", "owner", "troops", "fort", "resource")

    def __init__(self, tid, name, terrain, owner, troops, fort, resource):
        self.tid = tid
        self.name = name
        self.terrain = terrain
        self.owner = owner
        self.troops = troops
        self.fort = fort
        self.resource = resource

    def clone(self):
        """Return a detached copy used by snapshots and rollback."""
        return Territory(self.tid, self.name, self.terrain, self.owner,
                         self.troops, self.fort, self.resource)

    def power(self):
        """Integer power score used by leaderboards and reports."""
        return self.troops * 2 + self.fort * 3 + self.resource * 5


def build_world():
    """Construct the deterministic twelve-province map."""
    return [Territory(*row) for row in WORLD]


def terrain_def(terrain):
    """Defense percent for a terrain token (100 when unknown)."""
    return TERRAINS.get(terrain, 100)


def capacity(territory):
    """Maximum garrison a province can train to."""
    return territory.resource * 5 + 10


def validate_territory(territory):
    """Invariant check shared by loaders and repair diagnostics."""
    return (territory.terrain in TERRAINS
            and territory.owner in OWNERS
            and territory.troops >= 0
            and 0 <= territory.fort <= 10
            and 1 <= territory.resource <= 9)
