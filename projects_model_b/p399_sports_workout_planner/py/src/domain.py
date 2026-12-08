"""Workout-plan entities, domain constants and invariant helpers."""
from dataclasses import dataclass, field

SPORTS = ("RUN", "SWIM", "CYCLE", "LIFT")
GOALS = ("ENDURANCE", "POWER", "RECOVERY")
STATUSES = ("BASE", "RECOVERY", "BUILD", "PEAK")
TIPS = {
    "BASE": "FOUNDATION_CONSISTENCY",
    "RECOVERY": "TECHNIQUE_FIRST",
    "BUILD": "PROGRESSIVE_OVERLOAD",
    "PEAK": "DELOAD_AND_MOBILITY",
}


@dataclass
class Session:
    """One immutable recorded training bout."""
    seq: int
    sets: int
    reps: int
    load: int
    rpe: int
    volume: int
    strain: int


@dataclass
class Plan:
    """A named plan with an ordered session log."""
    plan_id: str
    sport: str
    goal: str
    weeks: int
    weekly: int
    sessions: list = field(default_factory=list)

    def capacity(self):
        return self.weeks * self.weekly


def create_plan(plan_id, sport, goal, weeks, weekly):
    """Build a validated plan entity."""
    return Plan(plan_id, sport, goal, weeks, weekly)


def create_session(seq, sets, reps, load, rpe):
    """Build a session while deriving volume and strain exactly."""
    volume = sets * reps * load
    strain = volume * rpe
    return Session(seq, sets, reps, load, rpe, volume, strain)


def status_for(plan):
    """Derive the four-way status from integer average strain."""
    count = len(plan.sessions)
    if count == 0:
        return "BASE"
    total = sum(item.strain for item in plan.sessions)
    average = total // count
    if average >= 3000:
        return "PEAK"
    if average >= 1200:
        return "BUILD"
    return "RECOVERY"


def tip_for(plan):
    """Return the deterministic coaching cue for a plan status."""
    return TIPS[status_for(plan)]
