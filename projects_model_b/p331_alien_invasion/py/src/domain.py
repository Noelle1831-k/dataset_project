"""Domain constants, contact construction and integer combat rules."""
from dataclasses import dataclass

TYPES = {
    "drone": (3, 10, 2, 5),
    "brute": (5, 18, 3, 10),
    "boss": (8, 30, 5, 20),
}
WEAPONS = {"rifle": (30, 5), "plasma": (55, 8), "emp": (45, 6)}
THREAT_BANDS = ((500, "LOW"), (1500, "GUARDED"), (4000, "ELEVATED"))


@dataclass
class Alien:
    """One tracked hostile contact."""
    ident: int
    sector: str
    kind: str
    power: int
    hp: int
    max_hp: int
    status: str
    reward: int


def normalize_sector(raw):
    """Accept one ASCII letter and normalize it to upper case."""
    if len(raw) != 1 or not ("A" <= raw.upper() <= "Z"):
        return None
    return raw.upper()


def build_alien(ident, sector, kind, power, difficulty):
    """Build a contact with deterministic HP and kill reward."""
    hp_factor, diff_factor, score_factor, bonus = TYPES[kind]
    max_hp = power * hp_factor + difficulty * diff_factor
    return Alien(ident, sector, kind, power, max_hp, max_hp, "active",
                 power * score_factor + bonus)


def weapon_damage(weapon, difficulty):
    """Base weapon damage grows linearly with the scenario difficulty."""
    base, per_level = WEAPONS[weapon]
    return base + per_level * difficulty


def resolve_damage(kind, weapon, difficulty):
    """Apply boss armor without ever producing zero or negative damage."""
    raw = weapon_damage(weapon, difficulty)
    if kind == "boss":
        raw -= 15
    return max(5, raw)


def threat_band(total_power):
    """Map aggregate active power to a stable defense posture."""
    for limit, label in THREAT_BANDS:
        if total_power <= limit:
            return label
    return "CRITICAL"
