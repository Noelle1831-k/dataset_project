"""Domain entities, formation constants, and invariant helpers."""

from dataclasses import dataclass, field


ROLES = ("TANK", "DPS", "HEALER", "SUPPORT")
MIN_PARTY_SIZE = 3
MAX_PARTY_SIZE = 5
ROLE_BONUS = 300
SIZE_BONUS = 100
MAX_SCORE = 10000


class DomainError(Exception):
    """Raised when an otherwise well-formed command breaks a domain rule."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Hero:
    """A registered adventurer with two scaled integer attributes."""

    hero_id: str
    role: str
    power: int
    synergy: int
    registered_step: int


@dataclass
class Party:
    """A named formation that references between three and five heroes."""

    party_id: str
    members: list = field(default_factory=list)
    formed_step: int = 0


def normalize_role(raw):
    """Return a canonical role or raise a domain error."""
    role = raw.upper()
    if role not in ROLES:
        raise DomainError("ERR BAD_ROLE")
    return role


def make_hero(hero_id, role, power, synergy, step):
    """Build a validated hero entity."""
    if power < 0 or power > MAX_SCORE or synergy < 0 or synergy > MAX_SCORE:
        raise DomainError("ERR BOUNDS")
    return Hero(hero_id, normalize_role(role), power, synergy, step)


def make_party(party_id, members, step):
    """Build a party after checking member count and uniqueness."""
    if len(members) < MIN_PARTY_SIZE or len(members) > MAX_PARTY_SIZE:
        raise DomainError("ERR PARTY_SIZE")
    if len(set(members)) != len(members):
        raise DomainError("ERR MEMBER_DUP")
    return Party(party_id, list(members), step)


def clamp_score(value):
    """Keep every published score within the common numeric domain."""
    if value < 0:
        return 0
    if value > MAX_SCORE:
        return MAX_SCORE
    return value
