"""Character entities, static progression tables and invariant helpers."""

from dataclasses import dataclass, field

RACES = ("HUMAN", "ELF", "DWARF", "ORC")
CLASSES = ("WARRIOR", "MAGE", "ROGUE", "CLERIC")
STATS = ("STR", "AGI", "INT", "VIT")
SLOTS = ("WEAPON", "ARMOR", "TRINKET")
MAX_LEVEL = 20

RACE_BASE = {
    "HUMAN": (5, 5, 5, 5),
    "ELF": (3, 7, 7, 3),
    "DWARF": (7, 3, 3, 7),
    "ORC": (8, 4, 2, 6),
}
CLASS_BONUS = {
    "WARRIOR": (3, 0, 0, 1),
    "MAGE": (0, 1, 5, 0),
    "ROGUE": (2, 2, 0, 0),
    "CLERIC": (0, 0, 2, 4),
}
ITEMS = {
    "SWORD": ("WEAPON", "STR", 4),
    "BOW": ("WEAPON", "AGI", 3),
    "STAFF": ("WEAPON", "INT", 5),
    "SHIELD": ("ARMOR", "VIT", 3),
    "ROBE": ("ARMOR", "INT", 2),
    "CHARM": ("TRINKET", "AGI", 2),
    "AMULET": ("TRINKET", "VIT", 1),
}


@dataclass
class Character:
    """A mutable builder sheet with base stats and equipped item names."""

    ident: str
    name: str
    race: str
    klass: str
    level: int = 1
    xp: int = 0
    points: int = 3
    stats: dict = field(default_factory=lambda: {key: 0 for key in STATS})
    equipment: dict = field(default_factory=lambda: {slot: "NONE" for slot in SLOTS})

    def score(self):
        """Return the exact integer power score of this character."""
        total = self.level * 100 + self.xp // 10
        weights = {"STR": 8, "AGI": 6, "INT": 7, "VIT": 5}
        for key in STATS:
            total += self.stats[key] * weights[key]
        return total

    def clone(self):
        """Return a detached copy suitable for a history snapshot."""
        return Character(self.ident, self.name, self.race, self.klass,
                         self.level, self.xp, self.points,
                         dict(self.stats), dict(self.equipment))


def build_character(ident, name, race, klass):
    """Build a level-one sheet from race and class base vectors."""
    race_vector = RACE_BASE[race]
    class_vector = CLASS_BONUS[klass]
    stats = {key: race_vector[index] + class_vector[index]
             for index, key in enumerate(STATS)}
    return Character(ident, name, race, klass, stats=stats)


def item_bonus(item):
    """Return (slot, stat, amount) for a catalog item or None for NONE."""
    if item == "NONE":
        return None
    return ITEMS[item]


def level_threshold(level):
    """Return experience needed to advance beyond the given level."""
    return 100 * level


def apply_experience(character, gain):
    """Add experience, apply repeated level-ups and grant two points each."""
    character.xp += gain
    while character.level < MAX_LEVEL and character.xp >= level_threshold(character.level):
        character.xp -= level_threshold(character.level)
        character.level += 1
        character.points += 2
    if character.level >= MAX_LEVEL:
        character.xp = min(character.xp, 10000)
    return character.level


def validate_item_for_slot(item, slot):
    """Check that a catalog item belongs in the requested equipment slot."""
    if item == "NONE":
        return True
    entry = ITEMS.get(item)
    return entry is not None and entry[0] == slot
