"""Domain entities, enumerations and invariant helpers for the organiser."""

from dataclasses import dataclass

SPORT_CODES = ("SOCCER", "HOOPS", "TENNIS", "RELAY")
STATUS_OPEN = "OPEN"
STATUS_FULL = "FULL"
STATUS_LIVE = "LIVE"
STATUSES = (STATUS_OPEN, STATUS_FULL, STATUS_LIVE)
FIX_SCHED = "SCHED"
FIX_FINAL = "FINAL"
RESULT_HOME = "WIN_HOME"
RESULT_DRAW = "DRAW"
RESULT_AWAY = "WIN_AWAY"
MAX_EVENTS = 32
MAX_REFS = 4
MAX_FIXTURES = 64
MAX_JOURNAL = 64
MAX_SCORE = 99
MAX_SLOT = 99
MAX_SEED = 32


@dataclass
class Event:
    eid: str
    sport: str
    capacity: int
    fee: int


@dataclass
class Team:
    event: str
    tid: str
    seed: int
    points: int = 0
    played: int = 0
    wins: int = 0
    draws: int = 0
    losses: int = 0
    goals_for: int = 0
    goals_against: int = 0


@dataclass
class Referee:
    event: str
    rid: str
    grade: int


@dataclass
class Fixture:
    event: str
    fid: str
    home: str
    away: str
    ref: str
    slot: int
    status: str = FIX_SCHED
    home_score: int = 0
    away_score: int = 0


def event_status(teams_count, capacity, final_count):
    """Derive the public status of an event from its counters."""
    if final_count > 0:
        return STATUS_LIVE
    if teams_count >= capacity:
        return STATUS_FULL
    return STATUS_OPEN


def score_result(home_score, away_score):
    """Classify a final score as a home win, draw or away win."""
    if home_score > away_score:
        return RESULT_HOME
    if home_score == away_score:
        return RESULT_DRAW
    return RESULT_AWAY


def seed_allowed(seed, capacity):
    """A seed must fit inside the roster capacity."""
    return 1 <= seed <= capacity


def valid_grade(grade):
    """Referee grades run from 1 (entry) to 5 (elite)."""
    return 1 <= grade <= 5
