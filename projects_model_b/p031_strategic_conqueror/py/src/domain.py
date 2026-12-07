"""Territory and empire entities, terrain rules, and deterministic world seeding."""
from dataclasses import dataclass

TERRAIN_NAMES = ("plain", "forest", "hill", "mountain")
TERRAIN_BP = {"plain": 100, "forest": 150, "hill": 200, "mountain": 300}
OWNER_NAMES = ("neutral", "empire", "enemy")
OWNER_IDS = {"neutral": 0, "empire": 1, "enemy": 2}
MAX_REGIONS = 60
MAX_GOLD = 1_000_000_000
MAX_TROOPS = 100_000
RECRUIT_COST = 3


@dataclass
class Territory:
    """A single province with terrain-scaled defensive strength."""
    tid: int
    terrain: str
    value: int
    defense: int
    owner: int = 0

    def power(self):
        """Defensive power in centitroops, including the enemy resolve bonus."""
        power = self.defense * TERRAIN_BP[self.terrain] // 100
        return power + 50 if self.owner == 2 else power

    def owner_name(self):
        """Canonical owner token used by renderers."""
        return OWNER_NAMES[self.owner]


@dataclass
class Empire:
    """Mutable campaign resources shared by all operations."""
    gold: int = 0
    troops: int = 0
    capacity: int = 10_000
    turn: int = 0
    captured: int = 0


def make_world(regions):
    """Build the deterministic territory roster for an INIT command."""
    world = []
    for tid in range(1, regions + 1):
        terrain = TERRAIN_NAMES[(tid - 1) % len(TERRAIN_NAMES)]
        value = 40 + ((tid * 37) % 160)
        defense = 20 + ((tid * 53) % 130)
        owner = 1 if tid == 1 else (2 if tid % 11 == 0 else 0)
        world.append(Territory(tid, terrain, value, defense, owner))
    return world


def territory_token(territory):
    """Render one territory in the stable canonical line format."""
    return (f"REGION id={territory.tid} terrain={territory.terrain} "
            f"value={territory.value} defense={territory.defense} "
            f"owner={territory.owner_name()} power={territory.power()}")


def clone_territory(territory):
    """Copy a territory for a journal snapshot."""
    return Territory(territory.tid, territory.terrain, territory.value,
                     territory.defense, territory.owner)
