"""Domain entities, class constants and invariant helpers for the crawl."""

MAX_HEROES = 32
MAX_DEPTH = 40
MAX_SNAPSHOTS = 64
HP_FLOOR = 1

CLASS_BASE_HP = {"WARRIOR": 46, "ROGUE": 38, "MAGE": 32}
CLASS_BASE_ATTACK = {"WARRIOR": 10, "ROGUE": 8, "MAGE": 12}
CLASSES = ("WARRIOR", "ROGUE", "MAGE")


class Hero:
    """A recruited adventurer with mutable run statistics."""

    __slots__ = ("hid", "name", "klass", "hp", "maxhp", "gold", "depth", "score")

    def __init__(self, hid, name, klass, hp, maxhp, gold, depth, score):
        self.hid = hid
        self.name = name
        self.klass = klass
        self.hp = hp
        self.maxhp = maxhp
        self.gold = gold
        self.depth = depth
        self.score = score

    def snapshot(self):
        """Flatten to a primitive tuple so snapshots are cheap and immutable."""
        return (self.hid, self.name, self.klass, self.hp, self.maxhp,
                self.gold, self.depth, self.score)


def restore_hero(row):
    """Rebuild a Hero from a snapshot tuple."""
    return Hero(row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7])


def is_class(raw):
    """True when the enum token names a playable class."""
    return raw in CLASSES


def build_hero(hid, name, klass):
    """Create a fresh level-zero hero with class derived base HP."""
    hp = CLASS_BASE_HP[klass]
    return Hero(hid, name, klass, hp, hp, 0, 0, 0)


def class_base(klass):
    """Attack contribution of the hero's class."""
    return CLASS_BASE_ATTACK[klass]


def monster_power(depth, hid):
    """Deterministic monster strength derived from depth and hero id."""
    return 12 + depth * 4 + (hid % 5) * 2


def attack_value(hero, power):
    """Hero attack roll: class base + declared power + HP bonus."""
    return class_base(hero.klass) + power + hero.hp // 10


def clamp_hp(hp):
    """HP never drops below the floor, so heroes are never removed by combat."""
    return hp if hp > HP_FLOOR else HP_FLOOR


def hero_line(hero):
    """Canonical HERO row used by REPORT mode=state."""
    return ("HERO id=%d name=%s class=%s hp=%d gold=%d depth=%d score=%d"
            % (hero.hid, hero.name, hero.klass, hero.hp, hero.gold,
               hero.depth, hero.score))


def match_line(hero):
    """Canonical MATCH row used by REPORT mode=filter."""
    return ("MATCH id=%d name=%s class=%s hp=%d gold=%d score=%d"
            % (hero.hid, hero.name, hero.klass, hero.hp, hero.gold,
               hero.score))
