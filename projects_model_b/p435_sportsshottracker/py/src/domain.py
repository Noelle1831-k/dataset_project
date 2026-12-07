"""Domain entities, vocabularies and invariant checks for shot tracking."""

from dataclasses import dataclass

SPORTS = ("basketball", "hockey", "soccer")
SHOT_TYPES = ("two", "three", "free", "lateral", "penalty")
OUTCOMES = ("made", "missed")
ZONES = ("rim", "short", "mid", "long", "deep")
MADE = "made"
MISSED = "missed"
ZONE_SPAN = 150


@dataclass
class Athlete:
    """Registered athlete with a stable display name and sport."""

    athlete_id: str
    name: str
    sport: str


@dataclass
class Shot:
    """One logged shot attempt, measured in whole centimetres."""

    shot_id: int
    athlete_id: str
    shot_type: str
    dist: int
    outcome: str


def build_athlete(athlete_id, name, sport):
    """Construct a validated athlete entity."""
    if sport not in SPORTS:
        raise ValueError("sport")
    return Athlete(athlete_id, name, sport)


def build_shot(shot_id, athlete_id, shot_type, dist, outcome):
    """Construct a validated shot entity with an explicit outcome."""
    if shot_type not in SHOT_TYPES or outcome not in OUTCOMES:
        raise ValueError("vocabulary")
    if dist < 0 or dist > 9999:
        raise ValueError("dist")
    return Shot(shot_id, athlete_id, shot_type, dist, outcome)


def zone_index(dist):
    """Map a distance onto the five fixed hot-zone bands."""
    idx = dist // ZONE_SPAN
    if idx > 4:
        idx = 4
    return idx


def zone_of(dist):
    """Return the canonical hot-zone name for a distance."""
    return ZONES[zone_index(dist)]


def is_made(shot):
    """Tell whether a shot entity counts as a made attempt."""
    return shot.outcome == MADE


def shot_signature(shot):
    """Compact deterministic rendering used by INSPECT-style output."""
    return "shot={} athlete={} type={} dist={} outcome={}".format(
        shot.shot_id, shot.athlete_id, shot.shot_type, shot.dist, shot.outcome
    )
