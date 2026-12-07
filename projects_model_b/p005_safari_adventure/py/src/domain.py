"""Wildlife entities, species constants, and deterministic scoring rules."""
from dataclasses import dataclass

SPECIES_BASE = {
    "LION": 12,
    "ELEPHANT": 10,
    "RHINO": 15,
    "CHEETAH": 9,
    "GIRAFFE": 7,
    "ZEBRA": 5,
    "HIPPO": 6,
}
ZONES = frozenset(("NORTH", "SOUTH", "EAST", "WEST"))
MAX_ID = 9999
MAX_COUNT = 50
MAX_DISTANCE = 99


class DomainRuleError(ValueError):
    """A domain invariant or vocabulary violation."""

    def __init__(self, code="BAD_VALUE"):
        super().__init__(code)
        self.code = code


def species_base(species):
    """Return the immutable point base for a species token."""
    value = SPECIES_BASE.get(species)
    if value is None:
        raise DomainRuleError("BAD_VALUE")
    return value


def zone_code(zone):
    """Validate and return a canonical zone token."""
    if zone not in ZONES:
        raise DomainRuleError("BAD_VALUE")
    return zone


def sighting_value(species, count, distance):
    """Compute the exact integer field value of a sighting."""
    bonus = 30 - distance
    if bonus < 0:
        bonus = 0
    return species_base(species) * count + 2 * bonus


def validate_identity(ident, count, distance):
    """Validate the numeric envelope shared by all sightings."""
    if ident < 1 or ident > MAX_ID:
        raise DomainRuleError()
    if count < 1 or count > MAX_COUNT:
        raise DomainRuleError()
    if distance < 0 or distance > MAX_DISTANCE:
        raise DomainRuleError()


@dataclass
class Sighting:
    """A registered animal observation and its accumulated activity."""

    ident: int
    species: str
    zone: str
    count: int
    distance: int
    photos: int = 0
    conservation: int = 0

    @property
    def value(self):
        """The immutable photographic value of this observation."""
        return sighting_value(self.species, self.count, self.distance)

    @property
    def max_shots(self):
        """Total lifetime photo capacity derived from the herd size."""
        return self.count * 2

    def to_state(self):
        """Serialize the entity for journal snapshots."""
        return {
            "id": self.ident,
            "species": self.species,
            "zone": self.zone,
            "count": self.count,
            "distance": self.distance,
            "photos": self.photos,
            "conservation": self.conservation,
        }

    @classmethod
    def from_state(cls, state):
        """Rebuild an entity from a trusted snapshot dictionary."""
        return cls(
            int(state["id"]),
            str(state["species"]),
            str(state["zone"]),
            int(state["count"]),
            int(state["distance"]),
            int(state["photos"]),
            int(state["conservation"]),
        )


def build_sighting(ident, species, zone, count, distance):
    """Validate vocabulary and construct a fresh sighting."""
    species_base(species)
    zone_code(zone)
    validate_identity(ident, count, distance)
    return Sighting(ident, species, zone, count, distance)
