"""Domain entities, enums and invariant-preserving builders."""
from dataclasses import dataclass

SPORTS = ("RUN", "SWIM", "CYCLE", "ROW")
EQUIPMENT = ("NONE", "BASIC", "ADVANCED")
GOALS = ("ENDURANCE", "SPEED", "STRENGTH", "RECOVERY")
PENDING = "PENDING"
COMPLETED = "COMPLETED"

SET_BASE = {"ENDURANCE": 3, "SPEED": 4, "STRENGTH": 5, "RECOVERY": 2}
REP_BASE = {"ENDURANCE": 12, "SPEED": 8, "STRENGTH": 6, "RECOVERY": 10}
EQUIP_LEVEL = {"NONE": 0, "BASIC": 1, "ADVANCED": 2}


def valid_athlete_id(value):
    """Accept a letter followed by up to fifteen identifier characters."""
    if not isinstance(value, str) or len(value) < 1 or len(value) > 16:
        return False
    if not value[0].isalpha() or not value[0].isascii():
        return False
    return all(ch.isalnum() or ch == "_" for ch in value) and value.isascii()


def equipment_bonus(equipment):
    """Return (extra sets, extra reps) for a selected equipment tier."""
    level = EQUIP_LEVEL.get(equipment, 0)
    return level, level * 2


@dataclass
class Athlete:
    """Mutable athlete profile; aggregate counters are kept invariant-safe."""
    athlete_id: str
    sport: str
    equipment: str
    total: int = 0
    fatigue: int = 0
    completed: int = 0
    alive: bool = True


@dataclass
class Plan:
    """A planned session that may be pending or completed."""
    plan_id: str
    athlete_id: str
    goal: str
    sets: int
    reps: int
    target: int
    status: str = PENDING
    score: int = 0
    alive: bool = True


@dataclass
class CompletionSnapshot:
    """Pre-completion state retained by the journal for rollback."""
    athlete_id: str
    plan_id: str
    total: int
    fatigue: int
    completed: int
    used: bool = False


def build_athlete(athlete_id, sport, equipment):
    """Construct a fresh athlete after enum validation has happened."""
    if sport not in SPORTS or equipment not in EQUIPMENT:
        return None
    return Athlete(athlete_id=athlete_id, sport=sport, equipment=equipment)


def plan_target(minutes, readiness):
    """Integer target load, always non-negative."""
    return minutes * (readiness + 20) // 10


def build_plan(plan_id, athlete_id, goal, readiness, minutes, equipment):
    """Build a pending plan using deterministic equipment adjustments."""
    if goal not in GOALS or equipment not in EQUIPMENT:
        return None
    extra_sets, extra_reps = equipment_bonus(equipment)
    return Plan(
        plan_id=plan_id,
        athlete_id=athlete_id,
        goal=goal,
        sets=SET_BASE[goal] + extra_sets,
        reps=REP_BASE[goal] + extra_reps,
        target=plan_target(minutes, readiness),
    )
