"""Character entities, role/path tables and integer power invariants."""

ROLES = {
    "warrior": (70, 30),
    "mage": (30, 70),
    "rogue": (40, 60),
    "cleric": (35, 65),
    "ranger": (55, 45),
}

PATHS = {
    "bulwark": (70, 30),
    "arcana": (25, 75),
    "hybrid": (50, 50),
}

TIERS = ((150, "legend"), (100, "elite"), (60, "veteran"), (30, "journeyman"))

LVL_LOW, LVL_HIGH = 1, 60
XP_LOW, XP_HIGH = 0, 100000
ATTR_LOW, ATTR_HIGH = 0, 300
SKILL_LOW, SKILL_HIGH = 0, 300
POOL_BASE = 8
POOL_PER_LVL = 2


def base_pool(level):
    """Development points granted on top of a fresh registration."""
    return POOL_BASE + level * POOL_PER_LVL


def weighted_score(role, attr, skill):
    """Role-weighted attribute/skill contribution, floor divided to an int."""
    attr_pct, skill_pct = ROLES[role]
    return (attr * attr_pct + skill * skill_pct) // 100


def power_of(role, attr, skill, level, xp):
    """Canonical non-negative power formula shared by every language port."""
    return weighted_score(role, attr, skill) + level * 5 + xp // 100


def tier_of(power):
    """Map a power value onto the descending tier ladder."""
    for floor, label in TIERS:
        if power >= floor:
            return label
    return "novice"


class Character:
    """Mutable roster entry; every derived number stays integral."""

    __slots__ = ("cid", "name", "role", "lvl", "xp", "attr", "skill", "pool")

    def __init__(self, cid, name, role, lvl, xp, attr, skill):
        self.cid = cid
        self.name = name
        self.role = role
        self.lvl = lvl
        self.xp = xp
        self.attr = attr
        self.skill = skill
        self.pool = base_pool(lvl)

    def power(self):
        return power_of(self.role, self.attr, self.skill, self.lvl, self.xp)

    def tier(self):
        return tier_of(self.power())

    def snapshot(self):
        """Three-field restore point captured before each mutation."""
        return (self.attr, self.skill, self.pool)

    def restore(self, snap):
        self.attr, self.skill, self.pool = snap[0], snap[1], snap[2]
