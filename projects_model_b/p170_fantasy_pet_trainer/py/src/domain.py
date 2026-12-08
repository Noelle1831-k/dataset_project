"""Domain entities, limits, and invariant-preserving pet builders."""

from dataclasses import dataclass

MAX_STAT = 10000
MAX_TRAIN = 1000
MILESTONE = 9000
SPECIES_NAMES = ("dragon", "unicorn", "phoenix")
SKILL_NAMES = ("power", "speed", "bond")


@dataclass
class Pet:
    """One trained fantasy creature with three bounded skills."""

    pet_id: str
    species: int
    power: int
    speed: int
    bond: int

    @property
    def total(self):
        return self.power + self.speed + self.bond

    def skill_value(self, skill):
        if skill == 0:
            return self.power
        if skill == 1:
            return self.speed
        return self.bond

    def with_skill(self, skill, value):
        """Return a fresh pet after replacing one clamped skill."""
        values = [self.power, self.speed, self.bond]
        values[skill] = clamp_stat(value)
        return Pet(self.pet_id, self.species, values[0], values[1], values[2])


def clamp_stat(value):
    """Clamp a skill to the domain's inclusive integer range."""
    if value < 0:
        return 0
    if value > MAX_STAT:
        return MAX_STAT
    return value


def build_pet(pet_id, species, power, speed, bond):
    """Construct a pet only after all domain limits have been validated."""
    if species < 0 or species >= len(SPECIES_NAMES):
        return None
    for value in (power, speed, bond):
        if value < 0 or value > MAX_STAT:
            return None
    return Pet(pet_id, species, power, speed, bond)


def species_name(code):
    """Render a stable code as its canonical species token."""
    if code < 0 or code >= len(SPECIES_NAMES):
        return "-"
    return SPECIES_NAMES[code]


def skill_name(code):
    """Render a stable skill code as its canonical token."""
    if code < 0 or code >= len(SKILL_NAMES):
        return "-"
    return SKILL_NAMES[code]
