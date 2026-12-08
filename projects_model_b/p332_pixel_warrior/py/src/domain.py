"""Domain constants, enemy builders and integer combat math."""

WEAPON_BONUS = {"sword": 6, "axe": 9, "spear": 4}
STATS = ("atk", "def", "spd")
ENEMY_NAMES = ("grunt", "brute", "wraith", "sentinel", "reaver")
MIN_DAMAGE = 1
KILL_BONUS = 50
BASE_HP = 40
HP_PER_ID = 7
HP_PER_LEVEL = 5
BASE_DEF = 2


def weapon_bonus(name):
    """Flat attack bonus for a weapon name, or None when unknown."""
    return WEAPON_BONUS.get(name)


def is_stat(name):
    """True when name is one of the trainable warrior stats."""
    return name in STATS


def wave_size(level):
    """Number of enemies seeded for a level."""
    return 6 + level * 2


def enemy_name(eid):
    """Stable archetype label for a numeric enemy id."""
    return ENEMY_NAMES[(eid - 1) % len(ENEMY_NAMES)]


def make_enemy(eid, level):
    """Build a full-health enemy record for a level."""
    hp = BASE_HP + eid * HP_PER_ID + level * HP_PER_LEVEL
    defense = BASE_DEF + eid % 4 + level
    return {
        "id": eid,
        "name": enemy_name(eid),
        "hp": hp,
        "max_hp": hp,
        "def": defense,
        "alive": True,
        "damage": 0,
    }


def upgrade_cost(level):
    """Score price of the next stat upgrade."""
    return 40 + level * 20


def resolve_damage(power, weapon, atk_level, defense):
    """Damage with an explicit floor of one point."""
    raw = power + weapon_bonus(weapon) + atk_level * 2 - defense
    return raw if raw > MIN_DAMAGE else MIN_DAMAGE


def kill_bonus(max_hp):
    """Flat plus toughness bounty awarded for a kill."""
    return KILL_BONUS + max_hp


def hp_pool(level):
    """Total seeded enemy health, used by the INIT reply."""
    total = 0
    for eid in range(1, wave_size(level) + 1):
        total += BASE_HP + eid * HP_PER_ID + level * HP_PER_LEVEL
    return total
