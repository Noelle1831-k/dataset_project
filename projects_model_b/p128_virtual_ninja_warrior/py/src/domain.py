"""Ninja entities, invariants, status values, and score tiers."""
from dataclasses import dataclass

ACTIVE = "ACTIVE"
DOWN = "DOWN"
TIERS = (("GENIN", 0), ("CHUNIN", 50), ("JONIN", 100), ("MASTER", 200))


@dataclass
class Ninja:
    ident: str
    name: str
    hp: int
    stamina: int
    stealth: int
    score: int = 0
    missions: int = 0
    status: str = ACTIVE


def make_ninja(ident, name, hp, stamina, stealth):
    """Build a valid freshly registered ninja."""
    if hp < 1 or hp > 100 or stamina < 0 or stamina > 100 or stealth < 0 or stealth > 100:
        raise ValueError("range")
    return Ninja(ident, name, hp, stamina, stealth, 0, 0, ACTIVE)


def status_for(hp):
    """Map remaining health to the only two legal statuses."""
    return ACTIVE if hp > 0 else DOWN


def clone(ninja):
    """Return a detached snapshot suitable for journal rollback."""
    return Ninja(ninja.ident, ninja.name, ninja.hp, ninja.stamina, ninja.stealth,
                 ninja.score, ninja.missions, ninja.status)


def tier_for(score):
    """Return the highest tier whose threshold has been reached."""
    label = TIERS[0][0]
    for name, threshold in TIERS:
        if score >= threshold:
            label = name
    return label


def tier_rank(score):
    """Return a numeric tier rank for promotion detection."""
    rank = 0
    for index, (_, threshold) in enumerate(TIERS):
        if score >= threshold:
            rank = index
    return rank
