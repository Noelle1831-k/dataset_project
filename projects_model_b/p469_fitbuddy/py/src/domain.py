"""FitBuddy entities, static exercise catalog, and domain invariants."""

from dataclasses import dataclass, field
from lexer import InputError, decode_choice

GOALS = ("WL", "MG", "EN")
LEVEL_MIN = 1
LEVEL_MAX = 5
EQUIP_MIN = 0
EQUIP_MAX = 31
ALERT_LOAD = 600
GOAL_ORDER = {
    "WL": ("CARDIO", "FULL", "CORE", "LEGS", "CHEST", "BACK"),
    "MG": ("CHEST", "BACK", "LEGS", "CORE", "FULL", "CARDIO"),
    "EN": ("CARDIO", "FULL", "LEGS", "BACK", "CORE", "CHEST"),
}


class DomainError(InputError):
    """A well-shaped value that violates a domain invariant."""

    def __init__(self, detail="domain"):
        super().__init__("DOMAIN", detail)


@dataclass(frozen=True)
class Exercise:
    """An immutable catalog exercise with equipment and goal metadata."""

    ex_id: str
    muscle: str
    intensity: int
    equipment: int
    goals: tuple


@dataclass
class User:
    """Mutable fitness profile plus its append-only workout records."""

    uid: str
    goal: str
    level: int
    equipment: int
    total_load: int = 0
    sessions: int = 0
    entries: list = field(default_factory=list)


def validate_level(value):
    """Return a level only when it lies in the supported 1..5 band."""
    if value < LEVEL_MIN or value > LEVEL_MAX:
        raise DomainError("level")
    return value


def validate_equipment(value):
    """Return a supported five-bit equipment mask."""
    if value < EQUIP_MIN or value > EQUIP_MAX:
        raise DomainError("equipment")
    return value


def validate_goal(token):
    """Normalize and validate a training goal token."""
    return decode_choice(token, GOALS, "goal")


def build_user(uid, goal_token, level, equipment):
    """Construct a fresh user from already-tokenized registration values."""
    goal = validate_goal(goal_token)
    return User(uid, goal, validate_level(level), validate_equipment(equipment))


def goal_rank(goal, muscle):
    """Return the goal-specific priority index for a muscle group."""
    order = GOAL_ORDER.get(goal, GOAL_ORDER["WL"])
    if muscle in order:
        return order.index(muscle) + 1
    return len(order) + 1


EXERCISES = (
    Exercise("E01", "CARDIO", 1, 0, ("WL", "EN")),
    Exercise("E02", "CARDIO", 2, 4, ("WL", "EN")),
    Exercise("E03", "CARDIO", 3, 4, ("EN", "WL")),
    Exercise("E04", "LEGS", 3, 0, ("WL", "EN", "MG")),
    Exercise("E05", "LEGS", 5, 8, ("MG",)),
    Exercise("E06", "CHEST", 2, 0, ("MG", "EN")),
    Exercise("E07", "CHEST", 4, 1, ("MG",)),
    Exercise("E08", "BACK", 3, 2, ("MG", "WL")),
    Exercise("E09", "BACK", 4, 2, ("MG", "EN")),
    Exercise("E10", "CORE", 2, 16, ("WL", "EN", "MG")),
    Exercise("E11", "CORE", 1, 0, ("WL", "MG")),
    Exercise("E12", "FULL", 1, 16, ("WL", "EN")),
    Exercise("E13", "FULL", 3, 1, ("WL", "EN")),
)
EX_BY_ID = {exercise.ex_id: exercise for exercise in EXERCISES}


def exercise_by_id(ex_id):
    """Find a catalog exercise by canonical identifier."""
    return EX_BY_ID.get(ex_id)


def load_for(exercise, minutes, rpe):
    """Apply the integer load formula shared by all language ports."""
    return minutes * rpe * (10 + 2 * exercise.intensity) // 10
