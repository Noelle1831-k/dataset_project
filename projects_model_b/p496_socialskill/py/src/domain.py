"""Domain constants, user entities, and progress invariants."""

from dataclasses import dataclass, field

SKILLS = ("communication", "empathy", "listening", "teamwork")
DEFAULT_GOAL = 100
MAX_TOTAL = 1000
BASIS = 10000


@dataclass
class User:
    """One community member and their four tracked skill lanes."""

    uid: str
    name: str
    focus: str
    points: dict = field(default_factory=dict)
    goals: dict = field(default_factory=dict)

    def clone(self):
        """Return an independent snapshot copy."""
        return User(self.uid, self.name, self.focus, dict(self.points), dict(self.goals))


def create_user(uid, name, focus):
    """Build a registered user with zero points and baseline goals."""
    if focus not in SKILLS:
        return None
    return User(uid, name, focus, {s: 0 for s in SKILLS}, {s: DEFAULT_GOAL for s in SKILLS})


def skill_pct(points, goal):
    """Convert non-negative points over a positive goal into basis points."""
    return min(BASIS, points * BASIS // goal)


def total_points(user):
    """Sum all four practice lanes."""
    return sum(user.points[s] for s in SKILLS)


def total_goal(user):
    """Sum all four current goals."""
    return sum(user.goals[s] for s in SKILLS)


def level_for(total):
    """Map total practice points onto a stable level label."""
    if total < 100:
        return "novice"
    if total < 250:
        return "developing"
    if total < 500:
        return "capable"
    return "confident"


def weakest_skill(user):
    """Pick the lowest-progress lane, preserving canonical skill order on ties."""
    best = SKILLS[0]
    best_pct = skill_pct(user.points[best], user.goals[best])
    for skill in SKILLS[1:]:
        pct = skill_pct(user.points[skill], user.goals[skill])
        if pct < best_pct:
            best, best_pct = skill, pct
    return best, best_pct
