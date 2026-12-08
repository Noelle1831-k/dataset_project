"""Target and mission entities plus their integer invariants."""

from dataclasses import dataclass

ACTIVE = 0
ELIMINATED = 1
MISSION_ACTIVE = 0
MISSION_FAILED = 1
MISSION_COMPLETED = 2

TARGET_LABELS = {ACTIVE: "ACTIVE", ELIMINATED: "ELIMINATED"}
MISSION_LABELS = {
    MISSION_ACTIVE: "ACTIVE",
    MISSION_FAILED: "FAILED",
    MISSION_COMPLETED: "COMPLETED",
}


@dataclass
class Target:
    """A high-value target tracked by the mission registry."""

    ident: str
    distance: int
    threat: int
    priority: int
    armor: int
    hp: int
    status: int = ACTIVE
    shots: int = 0
    best: int = 0


@dataclass
class Mission:
    """Mutable mission-wide counters and environmental parameters."""

    initialized: bool = False
    difficulty: int = 2
    wind: int = 0
    visibility: int = 80
    ammo: int = 30
    seed: int = 0
    shots: int = 0
    hits: int = 0
    misses: int = 0
    kills: int = 0
    score: int = 0
    exposure: int = 0
    status: int = MISSION_ACTIVE


def valid_ident(text):
    """Return true for compact ASCII identifiers such as T1 or VIP-2."""
    if not text or len(text) > 15:
        return False
    first = text[0]
    if not ("A" <= first <= "Z" or "a" <= first <= "z"):
        return False
    for char in text[1:]:
        letter = "A" <= char <= "Z" or "a" <= char <= "z"
        digit = "0" <= char <= "9"
        if not (letter or digit or char in "_-"):
            return False
    return True


def max_hp(armor):
    """Armor increases the durability of a target deterministically."""
    return 80 + armor * 15


def build_target(ident, distance, threat, priority, armor):
    """Construct a target and enforce all field invariants."""
    if not valid_ident(ident):
        raise ValueError("BAD_ARG")
    if distance < 100 or distance > 2500:
        raise ValueError("BAD_VALUE")
    if threat < 0 or threat > 100:
        raise ValueError("BAD_VALUE")
    if priority < 1 or priority > 5:
        raise ValueError("BAD_VALUE")
    if armor < 0 or armor > 20:
        raise ValueError("BAD_VALUE")
    health = max_hp(armor)
    return Target(ident, distance, threat, priority, armor, health)


def ident_checksum(ident):
    """Stable positive identifier hash used by the shot dispersion."""
    total = 0
    for index, char in enumerate(ident):
        total += (index + 1) * ord(char)
    return total


def target_label(target):
    """Canonical uppercase status token for a target."""
    return TARGET_LABELS[target.status]


def mission_label(status):
    """Canonical uppercase status token for the mission."""
    return MISSION_LABELS[status]
