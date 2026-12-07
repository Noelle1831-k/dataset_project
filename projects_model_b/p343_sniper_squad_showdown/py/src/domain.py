"""Domain entities, rifle catalogue and invariant checks."""

STATUS_READY = "READY"
STATUS_DEPLOYED = "DEPLOYED"
STATUS_KIA = "KIA"

RIFLE_BONUS = {
    "M24": 100,
    "AWM": 250,
    "SR25": 150,
    "TAC50": 400,
}

SKILL_POINT_CAP = 4000
RANGE_DIVISOR = 25
DISTANCE_DIVISOR = 8
HIT_FLOOR = 35
STEALTH_FLOOR = 20

VALID_STATUSES = (STATUS_READY, STATUS_DEPLOYED, STATUS_KIA)


class Operative:
    """A squad member with loadout, counters and scaled mission score."""

    __slots__ = ("oid", "rifle", "skill", "stealth", "range",
                 "status", "shots", "hits", "score")

    def __init__(self, oid, rifle, skill, stealth, rng):
        self.oid = oid
        self.rifle = rifle
        self.skill = skill
        self.stealth = stealth
        self.range = rng
        self.status = STATUS_READY
        self.shots = 0
        self.hits = 0
        self.score = 0

    def is_ready(self):
        """True while the operative may accept a new loadout."""
        return self.status == STATUS_READY

    def is_kia(self):
        """True once the operative is marked killed in action."""
        return self.status == STATUS_KIA


def rifle_is_valid(rifle):
    """Check membership in the fixed rifle catalogue."""
    return rifle in RIFLE_BONUS


def rifle_bonus(rifle):
    """Return the scaled bonus for a catalogue rifle, else zero."""
    return RIFLE_BONUS.get(rifle, 0)


def build_operative(fields, ident):
    """Construct an operative from decoded fields; None on any violation."""
    rifle = fields.get("rifle")
    skill = fields.get("skill")
    stealth = fields.get("stealth")
    rng = fields.get("range")
    if not rifle_is_valid(rifle):
        return None
    if skill is None or stealth is None or rng is None:
        return None
    if skill < 1 or skill > 100:
        return None
    if stealth < 0 or stealth > 100:
        return None
    if rng < 100 or rng > 2000:
        return None
    return Operative(ident, rifle, skill, stealth, rng)


def skill_component(skill):
    """Scaled marksmanship component, capped before scoring."""
    scaled = skill * 40
    if scaled > SKILL_POINT_CAP:
        return SKILL_POINT_CAP
    return scaled


def range_component(rng):
    """Non-negative floor division of engagement range."""
    return rng // RANGE_DIVISOR


def compute_points(skill, rng, rifle):
    """Deterministic integer mission score for a confirmed hit."""
    return skill_component(skill) + range_component(rng) + rifle_bonus(rifle)


def engagement_is_hit(skill, stealth, operative_range, distance):
    """Pure predicate deciding a shot, sign handled explicitly."""
    delta = distance - operative_range
    magnitude = delta if delta >= 0 else -delta
    penalty = magnitude // DISTANCE_DIVISOR
    effective = skill - penalty
    if effective < HIT_FLOOR:
        return False
    return stealth >= STEALTH_FLOOR
