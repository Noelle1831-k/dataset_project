"""Domain entities, role vocabulary and profile invariants."""
from dataclasses import dataclass

ROLE_ADULT = 0
ROLE_CHILD = 1
ROLE_SENIOR = 2
ROLE_NAMES = ("adult", "child", "senior")
ROLE_CODES = {"adult": ROLE_ADULT, "child": ROLE_CHILD, "senior": ROLE_SENIOR}
METRIC_NAMES = ("weight", "height", "bp_sys", "bp_dia", "steps")


@dataclass
class Member:
    id: str
    name: str
    age: int
    role: int
    weight10: int
    height_cm: int
    goal: int
    bp_sys: int = None
    bp_dia: int = None
    steps: int = None
    logs: int = 0


@dataclass
class Appointment:
    seq: int
    member_id: str
    kind: str
    day: int
    title: str


def role_from_text(text):
    """Resolve a role word to its stable numeric code."""
    return ROLE_CODES.get(text)


def role_name(code):
    """Return the display word for a role code, or 'unknown'."""
    if code < 0 or code >= len(ROLE_NAMES):
        return "unknown"
    return ROLE_NAMES[code]


def build_member(member_id, name, age, role, weight10, height_cm, goal):
    """Build a validated member entity from already decoded fields."""
    return Member(member_id, name, age, role, weight10, height_cm, goal)


def build_appointment(seq, member_id, kind, day, title):
    """Build an appointment row with a monotonic sequence number."""
    return Appointment(seq, member_id, kind, day, title)


def profile_is_valid(member):
    """Check invariants that every repository member must satisfy."""
    if member is None or not member.id or not member.name:
        return False
    if member.age < 0 or member.age > 120:
        return False
    if member.role not in ROLE_CODES.values():
        return False
    if member.weight10 < 100 or member.weight10 > 5000:
        return False
    if member.height_cm < 30 or member.height_cm > 250:
        return False
    if member.goal < 0 or member.goal > 50000:
        return False
    return member.logs >= 0
