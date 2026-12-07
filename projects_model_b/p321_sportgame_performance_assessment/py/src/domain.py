"""Domain entities, constants, bounds, and integer scoring rules."""
from dataclasses import dataclass

SPORTS = ("soccer", "basketball", "hockey", "tennis", "rugby")
FIELDS = ("goals", "assists", "minutes", "rating")
FILTER_SORTS = ("goals", "assists", "minutes", "rating", "rec")
RANK_METRICS = ("goals", "assists", "minutes", "rating", "score")
FIELD_LIMITS = {"goals": (0, 20), "assists": (0, 20), "minutes": (0, 120), "rating": (0, 100)}


def valid_token(text, max_len=16):
    if text is None or not text or len(text) > max_len:
        return False
    for char in text:
        if not (("a" <= char <= "z") or ("A" <= char <= "Z") or ("0" <= char <= "9")):
            if char not in "_-":
                return False
    return True


def valid_sport(value):
    return value in SPORTS


@dataclass
class Athlete:
    athlete: str
    sport: str
    position: str


@dataclass
class Record:
    rec: int
    athlete: str
    match: str
    goals: int
    assists: int
    minutes: int
    rating: int


def make_athlete(athlete, sport, position):
    if not valid_token(athlete) or not valid_token(position) or not valid_sport(sport):
        return None
    return Athlete(athlete, sport, position)


def make_record(rec, athlete, match, goals, assists, minutes, rating):
    if not valid_token(match):
        return None
    values = (goals, assists, minutes, rating)
    for field, value in zip(FIELDS, values):
        if not field_in_range(field, value):
            return None
    return Record(rec, athlete, match, goals, assists, minutes, rating)


def field_in_range(field, value):
    limits = FIELD_LIMITS.get(field)
    if limits is None or value is None:
        return False
    return limits[0] <= value <= limits[1]


def impact(record):
    return record.goals * 100 + record.assists * 60 + record.minutes + record.rating * 10


def record_metric(record, metric):
    return {"goals": record.goals, "assists": record.assists,
            "minutes": record.minutes, "rating": record.rating,
            "rec": record.rec, "score": impact(record)}.get(metric)
