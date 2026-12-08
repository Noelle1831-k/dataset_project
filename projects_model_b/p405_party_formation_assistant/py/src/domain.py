"""Domain entities, role constants and invariant checks."""

from dataclasses import dataclass, field, replace

ROLE_ORDER = ("TANK", "HEALER", "DPS", "SUPPORT")
POWER_MIN, POWER_MAX = 0, 1000
TIER_MIN, TIER_MAX = 1, 5
MAX_MEMBERS = 5
MAX_CHARS = 256
MAX_PARTIES = 128


@dataclass
class Character:
    """A roster member with combat stats."""
    cid: str
    role: str
    power: int
    synergy: int
    tier: int
    active: bool = True

    def copy(self):
        return replace(self)


@dataclass
class Party:
    """An ordered formation referencing character ids."""
    pid: str
    members: list = field(default_factory=list)
    active: bool = True

    def copy(self):
        return Party(self.pid, list(self.members), self.active)


def stat_in_range(value):
    """Power and synergy live in 0..1000 inclusive."""
    return POWER_MIN <= value <= POWER_MAX


def tier_in_range(value):
    """Tier lives in 1..5 inclusive."""
    return TIER_MIN <= value <= TIER_MAX


def build_character(cid, role, power, synergy, tier):
    """Build a validated character or None when an invariant fails."""
    if role not in ROLE_ORDER:
        return None
    if not stat_in_range(power) or not stat_in_range(synergy):
        return None
    if not tier_in_range(tier):
        return None
    return Character(cid, role, power, synergy, tier)


def build_party(pid, members):
    """Build a party when member count and duplication invariants hold."""
    if len(members) < 1 or len(members) > MAX_MEMBERS:
        return None
    seen = set()
    for cid in members:
        if cid in seen:
            return None
        seen.add(cid)
    return Party(pid, list(members))
