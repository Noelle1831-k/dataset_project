"""Domain entities, constants and invariant checks for the sanctuary."""

from dataclasses import dataclass

ACTIVE = "active"
RELEASED = "released"

SPECIES = frozenset({"owl", "fox", "otter", "turtle", "bear"})
HABITATS = frozenset({"aviary", "wetland", "forest", "burrow"})
CARE_KINDS = frozenset({"feed", "heal", "enrich"})
STATUSES = frozenset({ACTIVE, RELEASED})

CAPACITY = {"aviary": 4, "wetland": 6, "forest": 5, "burrow": 3}
CARING = {"feed": (4, 1), "heal": (2, 6), "enrich": (7, 0)}

WELLBEING_CAP = 100
RELEASE_FLOOR = 80
CONSERVATION_SCALE = 10000
OUTLIER_BAND = 20


@dataclass
class Animal:
    """A rescued resident tracked by the sanctuary registry."""

    ident: str
    species: str
    habitat: str
    health: int
    wellness: int
    status: str = ACTIVE
    care_units: int = 0

    def score(self):
        """Ranking score: wellness dominates, health breaks near ties."""
        return self.wellness * 10 + self.health

    def apply_care(self, kind, units):
        """Apply one care session with saturating caps on both stats."""
        wellness_gain, health_gain = CARING[kind]
        self.wellness = min(WELLBEING_CAP, self.wellness + wellness_gain * units)
        self.health = min(WELLBEING_CAP, self.health + health_gain * units)
        self.care_units += units


def build_animal(ident, species, habitat, health):
    """Create a resident whose intake wellness derives from integer arithmetic."""
    return Animal(ident, species, habitat, health, (health * 3) // 5)


def can_release(animal):
    """Release policy: an active resident must clear the wellbeing floor."""
    return animal.status == ACTIVE and animal.wellness >= RELEASE_FLOOR


def is_outlier(wellness, mean):
    """Flag residents whose wellbeing sits far from the sanctuary mean."""
    return abs(wellness - mean) >= OUTLIER_BAND
