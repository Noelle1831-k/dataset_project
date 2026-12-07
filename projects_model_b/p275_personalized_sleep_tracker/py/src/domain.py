"""Domain entities, sleep arithmetic and personal advice rules."""
from dataclasses import dataclass
from lexer import ParseError, decode_int, range_int

MIN_GOAL, MAX_GOAL = 240, 720

@dataclass
class User:
    """A sleep profile and its most recent measured habits."""
    uid: str
    bed: int
    wake: int
    goal: int
    quality: int = 50
    caffeine: int = 0
    exercise: int = 0
    logs: int = 0
    last_date: int = 0

@dataclass
class Log:
    """One recorded night belonging to a profile."""
    uid: str
    date: int
    quality: int
    caffeine: int
    exercise: int

def decode_hhmm(text):
    """Decode HHMM into a minute-of-day value."""
    raw = decode_int(text)
    if raw > 2359 or raw % 100 > 59:
        raise ParseError("ERR RANGE")
    return (raw // 100) * 60 + raw % 100

def encode_hhmm(minute):
    """Render minute-of-day as four zero-padded digits."""
    return f"{minute // 60:02d}{minute % 60:02d}"

def validate_date(text):
    """Validate a compact Gregorian calendar date."""
    raw = decode_int(text)
    month, day = raw // 100 % 100, raw % 100
    if raw < 20000101 or raw > 21001231 or not 1 <= month <= 12 or not 1 <= day <= 31:
        raise ParseError("ERR RANGE")
    return raw

def duration_minutes(bed, wake):
    """Return clockwise elapsed sleep minutes."""
    return (wake - bed + 1440) % 1440

def habit_score(caffeine, exercise):
    """Map caffeine and exercise into a bounded habit score."""
    return max(0, min(100, 100 - 6 * caffeine + 4 * exercise))

def score_for(user):
    """Compute the deterministic integer sleep score."""
    duration = duration_minutes(user.bed, user.wake)
    duration_score = 100 - min(100, abs(duration - user.goal) // 2)
    habit = habit_score(user.caffeine, user.exercise)
    return (40 * duration_score + 30 * user.quality + 30 * habit) // 100

def advice_for(user):
    """Choose the highest-priority personalized recommendation."""
    duration = duration_minutes(user.bed, user.wake)
    if abs(duration - user.goal) > 45:
        return "ADJUST_DURATION"
    if user.caffeine >= 6:
        return "REDUCE_CAFFEINE"
    if user.exercise < 3:
        return "MORE_EXERCISE"
    return "MAINTAIN"

def make_user(uid, bed, wake, goal):
    """Build a registered profile with neutral baseline habits."""
    return User(uid=uid, bed=bed, wake=wake, goal=goal)

def make_log(uid, date, quality, caffeine, exercise):
    """Build a validated night record."""
    return Log(uid=uid, date=range_int(str(date), 20000101, 21001231),
               quality=quality, caffeine=caffeine, exercise=exercise)
