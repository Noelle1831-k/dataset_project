"""CustomFit entities, exercise catalog, and invariant-preserving builders."""

from dataclasses import dataclass, field

GOALS = ("strength", "endurance", "weight_loss", "mobility")
EQUIPMENTS = ("bodyweight", "basic", "gym")
EQUIP_RANK = {"bodyweight": 0, "basic": 1, "gym": 2}
GOAL_POOLS = {
    "strength": ("E01", "E02", "E03", "E04", "E07", "E09", "E10", "E15"),
    "endurance": ("E08", "E14", "E06", "E05", "E11"),
    "weight_loss": ("E05", "E08", "E06", "E14", "E11", "E01", "E04"),
    "mobility": ("E12", "E13", "E16", "E03", "E08"),
}


@dataclass(frozen=True)
class Exercise:
    code: str
    name: str
    focus: str
    min_level: int
    equipment: int
    load: int


CATALOG = (
    Exercise("E01", "Squat", "strength", 1, 0, 6),
    Exercise("E02", "PushUp", "strength", 1, 0, 5),
    Exercise("E03", "Plank", "core", 1, 0, 4),
    Exercise("E04", "Lunge", "strength", 2, 0, 7),
    Exercise("E05", "Burpee", "cardio", 2, 0, 8),
    Exercise("E06", "JumpRope", "cardio", 2, 1, 7),
    Exercise("E07", "Row", "strength", 2, 1, 9),
    Exercise("E08", "Run", "cardio", 1, 0, 8),
    Exercise("E09", "Deadlift", "strength", 3, 2, 12),
    Exercise("E10", "BenchPress", "strength", 3, 2, 11),
    Exercise("E11", "KettlebellSwing", "cardio", 2, 1, 9),
    Exercise("E12", "YogaFlow", "mobility", 1, 0, 4),
    Exercise("E13", "HipMobility", "mobility", 1, 0, 3),
    Exercise("E14", "Cycling", "cardio", 1, 1, 6),
    Exercise("E15", "PullUp", "strength", 3, 1, 10),
    Exercise("E16", "Stretch", "mobility", 1, 0, 2),
)
BY_CODE = {ex.code: ex for ex in CATALOG}


@dataclass
class Session:
    day: int
    minutes: int
    load: int
    routine: str


@dataclass
class Plan:
    plan_id: str
    revision: int
    sessions: list = field(default_factory=list)
    rest_days: int = 0
    weekly_minutes: int = 0
    total_load: int = 0


@dataclass
class User:
    user_id: str
    level: int
    goal: str
    days: int
    minutes: int
    equipment: str
    adherence: int = 0
    revision: int = 1
    plan: object = None


def seed_of(user_id):
    """Stable catalog seed that does not depend on language hash randomization."""
    total = 0
    for ch in user_id:
        total += ord(ch)
    return total % 16


def eligible_exercises(goal, level, equipment):
    """Return the goal pool entries allowed by level and equipment rank."""
    rank = EQUIP_RANK[equipment]
    return tuple(BY_CODE[code] for code in GOAL_POOLS[goal]
                 if BY_CODE[code].min_level <= level and BY_CODE[code].equipment <= rank)
