"""Domain entities, invariant bounds and the pure combat arithmetic."""

MAX_HEROES = 64
MAX_VILLAINS = 32
JOURNAL_CAP = 4096
CRIT_COMBO = 5
ARMOR_BPS_MAX = 9000

POWER_MIN, POWER_MAX = 1, 999
AGILITY_MIN, AGILITY_MAX = 1, 999
ENERGY_MIN, ENERGY_MAX = 0, 100000
COMBO_MIN, COMBO_MAX = 1, 20
HP_MIN, HP_MAX = 1, 100000
THREAT_MIN, THREAT_MAX = 1, 10
TOPK_MIN, TOPK_MAX = 1, 64
DAMAGE_MIN, DAMAGE_MAX = 0, 1000000000


class Hero:
    """Registered superhero with persistent combat statistics."""

    def __init__(self, hid, name, power, agility, energy):
        self.hid = hid
        self.name = name
        self.power = power
        self.agility = agility
        self.energy = energy
        self.energy_max = energy
        self.strikes = 0
        self.total_damage = 0

    def invariant(self):
        """Guard against energy or statistic drift after replay."""
        return (0 <= self.energy <= self.energy_max
                and self.strikes >= 0 and self.total_damage >= 0)


class Villain:
    """Villain target whose hp pool absorbs every capped strike."""

    def __init__(self, vid, hp, armor, threat):
        self.vid = vid
        self.hp = hp
        self.hp_max = hp
        self.armor = armor
        self.threat = threat
        self.strikes = 0
        self.total_damage = 0

    def defeated(self):
        """A villain is defeated exactly when its hp pool is exhausted."""
        return self.hp == 0

    def invariant(self):
        """hp may never leave its original pool range."""
        return 0 <= self.hp <= self.hp_max


def combo_cost(combo):
    """Energy spent by a combo of the given size."""
    return 3 + combo * 2


def raw_power(power, agility, combo):
    """Unmitigated combo output before armor mitigation."""
    return power * 100 + agility * combo * 7 + combo * combo * 3


def armor_reduce(raw, armor):
    """Apply basis-point armor with non-negative integer floor division."""
    return raw * (10000 - armor) // 10000


def crit_scale(effective, combo):
    """Combo chains of five or more land a 1.5x critical multiplier."""
    if combo >= CRIT_COMBO:
        return effective * 3 // 2
    return effective


def strike_damage(power, agility, combo, armor, hp):
    """Full pipeline: raw output, armor, critical, then hp cap."""
    effective = crit_scale(armor_reduce(raw_power(power, agility, combo), armor), combo)
    return effective if effective < hp else hp


def build_hero(hid, name, power, agility, energy):
    """Build a hero only when all supplied values satisfy the bounds."""
    if not (POWER_MIN <= power <= POWER_MAX and AGILITY_MIN <= agility <= AGILITY_MAX):
        return None
    if not ENERGY_MIN <= energy <= ENERGY_MAX:
        return None
    return Hero(hid, name, power, agility, energy)


def build_villain(vid, hp, armor, threat):
    """Build a villain only when all supplied values satisfy the bounds."""
    if not (HP_MIN <= hp <= HP_MAX and 0 <= armor <= ARMOR_BPS_MAX):
        return None
    if not THREAT_MIN <= threat <= THREAT_MAX:
        return None
    return Villain(vid, hp, armor, threat)
