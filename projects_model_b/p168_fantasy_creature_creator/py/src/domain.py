"""Creature entities, species policy table and exact integer scoring."""

SPECIES = {
    "dragon": (0, "head"),
    "sylph": (120, "wings"),
    "kraken": (200, "body"),
    "wyrm": (300, "tail"),
    "sprite": (90, "pattern"),
}
PARTS = ("head", "body", "wings", "tail")
TIER_MIN = 1
TIER_MAX = 9
PATTERN_MIN = 0
PATTERN_MAX = 5
HUE_MAX = 359
GEN_START = 1


class Creature:
    """One forged creature; derived numbers are always recomputed."""

    __slots__ = ("cid", "name", "species", "head", "body", "wings", "tail",
                 "pattern", "hue", "gen")

    def __init__(self, cid, name, species, head, body, wings, tail, pattern, hue):
        self.cid = cid
        self.name = name
        self.species = species
        self.head = head
        self.body = body
        self.wings = wings
        self.tail = tail
        self.pattern = pattern
        self.hue = hue
        self.gen = GEN_START


def species_known(name):
    """True when the species token exists in the policy table."""
    return name in SPECIES


def part_known(part):
    """True when the token names an evolvable body part."""
    return part in PARTS


def part_tier(creature, part):
    """Read the tier of a named part with an explicit dispatch table."""
    values = {"head": creature.head, "body": creature.body,
              "wings": creature.wings, "tail": creature.tail}
    return values[part]


def raise_tier(creature, part):
    """Increment a part tier by one in place, leaving other parts alone."""
    if part == "head":
        creature.head += 1
    elif part == "body":
        creature.body += 1
    elif part == "wings":
        creature.wings += 1
    elif part == "tail":
        creature.tail += 1
    creature.gen += 1


def clone(creature):
    """Detached copy used for journal snapshots."""
    copy = Creature(creature.cid, creature.name, creature.species, creature.head,
                    creature.body, creature.wings, creature.tail,
                    creature.pattern, creature.hue)
    copy.gen = creature.gen
    return copy


def symmetry_bp(creature):
    """Symmetry expressed in basis points, clamped at zero."""
    penalty = 900 * abs(creature.head - creature.tail)
    penalty += 700 * abs(creature.body - creature.wings)
    return 10000 - min(10000, penalty)


def hue_bp(creature):
    """Palette fit against the species hue, wrapped at the 360 colour wheel."""
    base = SPECIES[creature.species][0]
    distance = abs(creature.hue - base)
    distance = min(distance, 360 - distance)
    return 10000 - min(10000, 25 * distance)


def power(creature):
    """Tier-driven raw power with a favoured-part bonus."""
    favored = SPECIES[creature.species][1]
    bonus = 3 * creature.pattern if favored == "pattern" else 3 * part_tier(creature, favored)
    return (7 * creature.head + 5 * creature.body + 6 * creature.wings
            + 4 * creature.tail + 2 * creature.pattern
            + (creature.hue % 11) + bonus)


def rarity(creature):
    """Integer rarity index; generation growth inflates it slowly."""
    tiers = creature.head + creature.body + creature.wings + creature.tail
    return 11 * tiers + 7 * creature.pattern + (creature.hue % 13) + 5 * creature.gen


def score(creature):
    """Canonical composite score used by every ranking and statistic."""
    return (power(creature) * 100 + symmetry_bp(creature) // 10
            + hue_bp(creature) // 20 + rarity(creature))


def describe(creature):
    """Stable one-line record rendering for FILTER output."""
    return ("CREATURE id=%s name=%s species=%s score=%d rarity=%d gen=%d "
            "head=%d body=%d wings=%d tail=%d pattern=%d hue=%d"
            % (creature.cid, creature.name, creature.species, score(creature),
               rarity(creature), creature.gen, creature.head, creature.body,
               creature.wings, creature.tail, creature.pattern, creature.hue))
