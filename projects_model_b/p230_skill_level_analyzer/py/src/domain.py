"""Domain entities, rating arithmetic, and status invariants."""

from dataclasses import dataclass

ATTR_MIN = 0
ATTR_MAX = 100
COMPLEXITY_MIN = 1
COMPLEXITY_MAX = 10
PROGRESSION_MIN = 0
PROGRESSION_MAX = 100
READY = "READY"
TRAINING = "TRAINING"
BLOCKED = "BLOCKED"
READY_LIMIT = 350
TRAINING_LIMIT = 650
OUTLIER_MARGIN = 200


@dataclass
class Skill:
    """One immutable-by-convention skill registry entry."""
    skill: str
    attr: int
    complexity: int
    progression: int

    def score(self):
        """Compute the exact integer difficulty rating."""
        return 100 + 3 * self.attr + 40 * self.complexity + 2 * (100 - self.progression)

    def status(self):
        """Map the rating onto a readiness band."""
        return status_for(self.score())

    def with_changes(self, attr=None, complexity=None, progression=None):
        """Return a new entry after applying supplied field changes."""
        return Skill(
            self.skill,
            self.attr if attr is None else attr,
            self.complexity if complexity is None else complexity,
            self.progression if progression is None else progression,
        )


def status_for(score):
    """Classify an integer score without floating-point rounding."""
    if score <= READY_LIMIT:
        return READY
    if score <= TRAINING_LIMIT:
        return TRAINING
    return BLOCKED


def build_skill(skill_id, attr, complexity, progression):
    """Validate and construct a domain entry."""
    if not skill_id:
        return None
    if not (ATTR_MIN <= attr <= ATTR_MAX):
        return None
    if not (COMPLEXITY_MIN <= complexity <= COMPLEXITY_MAX):
        return None
    if not (PROGRESSION_MIN <= progression <= PROGRESSION_MAX):
        return None
    return Skill(skill_id, attr, complexity, progression)


def clone_skill(skill):
    """Copy one record for an isolated history snapshot."""
    return Skill(skill.skill, skill.attr, skill.complexity, skill.progression)


def render_status_row(skill):
    """Canonical row shared by query output."""
    return (
        f"SKILL {skill.skill} score={skill.score()} status={skill.status()} "
        f"attr={skill.attr} complexity={skill.complexity} progression={skill.progression}"
    )
