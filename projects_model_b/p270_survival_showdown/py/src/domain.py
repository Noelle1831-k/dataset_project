"""Domain constants, typed entities and invariant helpers."""
from dataclasses import dataclass

HP_CAP = 200
AMMO_CAP = 300
ARMOR_CAP = 100
ENEMY_CAP = 120
MAX_SECTOR = 9
KINDS = ("grunt", "brute", "stalker")
WEAPON_KEYS = ("pistol", "rifle", "smg", "shotgun")
SUPPLY_KEYS = ("medkit", "ammo", "armor")


@dataclass
class Weapon:
    """Immutable weapon stat block in integer units."""
    cost: int
    multiplier: int
    reach: int


WEAPONS = {
    "pistol": Weapon(1, 2, 3),
    "rifle": Weapon(3, 4, 5),
    "smg": Weapon(2, 3, 2),
    "shotgun": Weapon(4, 5, 1),
}
SUPPLY_PRICES = {"medkit": 12, "ammo": 4, "armor": 9}


@dataclass
class Player:
    """Player survival state; hp zero means the run is over."""
    hp: int
    ammo: int
    armor: int
    sector: int
    base_wave: int

    def alive(self):
        """Report whether the player can still act."""
        return self.hp > 0


@dataclass
class Enemy:
    """Indexed arena target with stable identity and combat stats."""
    ident: str
    kind: str
    hp: int
    max_hp: int
    threat: int
    sector: int
    active: bool
    spawned_tick: int

    def state_word(self):
        """Return the canonical filter/report state word."""
        return "active" if self.active else "down"


def build_player(hp, ammo, armor, sector, wave):
    """Construct a player after all lexer bounds have passed."""
    if hp > HP_CAP or ammo > AMMO_CAP or armor > ARMOR_CAP:
        raise ValueError("resource cap")
    return Player(hp, ammo, armor, sector, wave)


def build_enemy(ident, kind, hp, threat, sector, tick):
    """Construct an enemy and preserve its initial hp as the score basis."""
    if kind not in KINDS:
        raise ValueError("kind")
    if hp > HP_CAP or sector > MAX_SECTOR:
        raise ValueError("bounds")
    return Enemy(ident, kind, hp, hp, threat, sector, True, tick)


def current_wave(player, kills):
    """Wave grows every four confirmed kills, capped at twenty."""
    return min(20, player.base_wave + kills // 4)


def supply_target(player, kind):
    """Return the mutable resource and cap for a supply purchase."""
    if kind == "medkit":
        return "hp", HP_CAP
    if kind == "ammo":
        return "ammo", AMMO_CAP
    return "armor", ARMOR_CAP
