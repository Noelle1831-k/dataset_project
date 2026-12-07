"""Domain entities, protocol constants, and invariant constructors."""

from dataclasses import dataclass, field

SPORTS = ("running", "cycling", "swimming", "lifting")
SCORE_MIN, SCORE_MAX = 0, 1000
MINUTES_MIN, MINUTES_MAX = 1, 600
LIMIT_MIN, LIMIT_MAX = 1, 20
ROLLBACK_MIN, ROLLBACK_MAX = 1, 100
MUTATING_COMMANDS = frozenset(("REGISTER", "LOG", "UPDATE", "REMOVE", "ROLLBACK"))
QUERY_COMMANDS = frozenset(("REPORT", "RANK"))
CONTROL_COMMANDS = frozenset(("EXIT", "QUIT"))


class DomainError(Exception):
    """Raised when a domain invariant cannot be satisfied."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Performance:
    """One athlete's result in one named game."""

    game: str
    score: int
    minutes: int
    seq: int


@dataclass
class Athlete:
    """Registered athlete with a stable sport and ordered performances."""

    athlete_id: str
    sport: str
    records: dict = field(default_factory=dict)


def validate_sport(sport):
    """Return the sport or raise a domain error."""
    if sport not in SPORTS:
        raise DomainError("SPORT")
    return sport


def make_athlete(athlete_id, sport):
    """Build a validated athlete profile."""
    return Athlete(athlete_id, validate_sport(sport))


def make_performance(game, score, minutes, seq):
    """Build a validated performance record."""
    if score < SCORE_MIN or score > SCORE_MAX:
        raise DomainError("ARG")
    if minutes < MINUTES_MIN or minutes > MINUTES_MAX:
        raise DomainError("ARG")
    return Performance(game, score, minutes, seq)


def ordered_records(records):
    """Return a record map's values in logging order."""
    if hasattr(records, "records"):
        records = records.records
    return sorted(records.values(), key=lambda item: item.seq)


def sport_has_records(athlete):
    """Tell whether an athlete has at least one logged performance."""
    return len(athlete.records) > 0
