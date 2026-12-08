"""Domain entities, immutable rifle profiles and integer combat formulas."""
from dataclasses import dataclass

RIFLE_STATS = {
    "M24": (18, 12, 55),
    "AWM": (30, 8, 75),
    "BARRETT": (42, 5, 92),
}


@dataclass
class Sniper:
    ident: str
    lane: int
    rifle: str
    skill: int
    ammo: int
    damage: int
    range_limit: int
    score: int = 0
    kills: int = 0
    shots: int = 0


@dataclass
class Enemy:
    ident: str
    lane: int
    hp: int
    max_hp: int
    speed: int
    reward: int
    progress: int = 0
    active: bool = True


def build_sniper(ident, lane, rifle, skill):
    """Construct a sniper and precompute its per-shot damage."""
    base, magazine, reach = RIFLE_STATS[rifle]
    damage = base + (base * skill) // 100
    return Sniper(ident, lane, rifle, skill, magazine, damage, reach)


def build_enemy(ident, lane, hp, speed, reward):
    """Construct an enemy at the outer edge of its lane."""
    return Enemy(ident, lane, hp, hp, speed, reward, 0, True)


def breach_damage(enemy):
    """Compute deterministic damage caused by one enemy reaching the base."""
    return 5 + enemy.hp // 10


def apply_hit(enemy, damage):
    """Apply a hit and report the surviving hp and kill flag."""
    remaining = enemy.hp - damage
    if remaining <= 0:
        enemy.hp = 0
        enemy.active = False
        return 0, True
    enemy.hp = remaining
    return remaining, False
