"""Arena entities, role bases, gear modifiers and combat invariants."""
from dataclasses import dataclass

ROLE_BASE = {
    "STRIKER": (100, 14, 4),
    "GUARDIAN": (120, 10, 7),
    "RAVAGER": (90, 16, 3),
}
GEAR_BONUS = {
    "BLADE": (0, 6, 0),
    "AEGIS": (0, 0, 4),
    "CORE": (20, 0, 0),
    "AMP": (0, 2, 2),
}
ROLE_NAMES = tuple(ROLE_BASE)
GEAR_NAMES = tuple(GEAR_BONUS)


@dataclass
class Player:
    """Mutable fighter record; all combat values are plain integers."""
    pid: str
    role: str
    base_hp: int
    max_hp: int
    hp: int
    atk: int
    defn: int
    item: str
    score: int = 0
    wins: int = 0
    losses: int = 0
    kos: int = 0

    def alive(self):
        return self.hp > 0

    def copy(self):
        return Player(self.pid, self.role, self.base_hp, self.max_hp, self.hp,
                      self.atk, self.defn, self.item, self.score, self.wins,
                      self.losses, self.kos)


def build_player(pid, role):
    """Construct a full-health fighter from a normalized role name."""
    if role not in ROLE_BASE:
        return None, "UNKNOWN_ROLE"
    hp, atk, defn = ROLE_BASE[role]
    return Player(pid, role, hp, hp, hp, atk, defn, "-"), None


def apply_gear(player, item):
    """Replace gear and recompute stats from role bases; clamp current hp."""
    if item not in GEAR_BONUS:
        return "UNKNOWN_ITEM"
    hp_bonus, atk_bonus, def_bonus = GEAR_BONUS[item]
    base = ROLE_BASE[player.role]
    player.max_hp = base[0] + hp_bonus
    player.atk = base[1] + atk_bonus
    player.defn = base[2] + def_bonus
    player.item = item
    if player.hp > player.max_hp:
        player.hp = player.max_hp
    return None


def strike_damage(attacker, target):
    """Resolve the integer damage policy for one attack."""
    damage = attacker.atk - target.defn
    if damage < 1:
        damage = 1
    if attacker.role == "STRIKER":
        damage += 2
    if attacker.hp * 2 <= attacker.max_hp:
        damage += 3
    return damage
