"""Domain entities, canonical constants, and invariant-preserving builders."""

from lexer import as_choice, as_id, as_int

GOALS = ("strength", "endurance", "mobility")
EQUIPMENT = ("none", "bands", "dumbbells", "barbell", "bench")
MUSCLES = ("upper", "lower", "core", "full", "cardio")
MUSCLE_ORDER = ("cardio", "core", "full", "lower", "upper")
METRICS = ("points", "minutes", "sessions")

GOAL_WEIGHTS = {
    "strength": {"upper": 40, "lower": 40, "core": 25, "full": 20, "cardio": 5},
    "endurance": {"upper": 10, "lower": 30, "core": 20, "full": 20, "cardio": 40},
    "mobility": {"upper": 10, "lower": 20, "core": 40, "full": 35, "cardio": 5},
}


class Profile:
    """A registered trainee with preferences and cumulative training totals."""

    def __init__(self, user, goal, level, equipment, minutes):
        self.user = user
        self.goal = goal
        self.level = level
        self.equipment = equipment
        self.minutes = minutes
        self.sessions = 0
        self.points = 0
        self.total_minutes = 0
        self.total_reps = 0
        self.total_effort = 0
        self.effort_hist = [0, 0, 0, 0, 0, 0]
        self.muscle_points = {name: 0 for name in MUSCLES}


class Exercise:
    """One library movement with a fixed training cost and difficulty."""

    def __init__(self, ex, name, muscle, equipment, level, minutes, intensity):
        self.ex = ex
        self.name = name
        self.muscle = muscle
        self.equipment = equipment
        self.level = level
        self.minutes = minutes
        self.intensity = intensity


def clone_profile(profile):
    """Create an independent profile snapshot for the transaction journal."""
    if profile is None:
        return None
    copy = Profile(profile.user, profile.goal, profile.level,
                   profile.equipment, profile.minutes)
    copy.sessions = profile.sessions
    copy.points = profile.points
    copy.total_minutes = profile.total_minutes
    copy.total_reps = profile.total_reps
    copy.total_effort = profile.total_effort
    copy.effort_hist = list(profile.effort_hist)
    copy.muscle_points = dict(profile.muscle_points)
    return copy


def build_profile(args):
    """Validate profile fields and return a fresh aggregate-free profile."""
    return Profile(
        as_id(args, "user"),
        as_choice(args, "goal", GOALS),
        as_int(args, "level", 1, 5),
        as_choice(args, "equipment", EQUIPMENT),
        as_int(args, "minutes", 10, 180),
    )


def build_exercise(args):
    """Validate exercise fields and return a domain exercise."""
    return Exercise(
        as_id(args, "ex"),
        as_id(args, "name"),
        as_choice(args, "muscle", MUSCLES),
        as_choice(args, "equipment", EQUIPMENT),
        as_int(args, "level", 1, 5),
        as_int(args, "minutes", 5, 60),
        as_int(args, "intensity", 1, 5),
    )


def is_compatible(profile, exercise):
    """Check equipment access and one-level progression tolerance."""
    gear_ok = exercise.equipment == "none" or exercise.equipment == profile.equipment
    return gear_ok and exercise.level <= profile.level + 1
